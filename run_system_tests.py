#!/usr/bin/env python3
"""System test driver for the Library Management System.

Runs ./library_system with scripted keyboard input, in a fresh temporary
folder with a copy of the data files, and checks the program output and
the saved data files.  Usage:  python3 run_system_tests.py [path/to/repo]
"""
import os, re, sys, json, shutil, subprocess, tempfile, time, datetime

REPO = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.getcwd()
BIN = os.path.join(REPO, "library_system")
DATA = ["Books.txt", "Members.txt", "Reservations.txt"]
NOW = int(time.time())
DAY = 86400


def read(name):
    with open(os.path.join(REPO, name), newline="") as f:
        return f.read()


def menu(n, *lines):
    """Open sub-menu n, type the given lines, go back (0) and exit (0)."""
    return [str(n)] + list(lines) + ["0", "0"]


def clean(raw):
    t = re.sub(r"Enter [^:\n]*:\s*", "", raw)
    out = []
    for line in t.splitlines():
        s = line.strip()
        if not s or "=====" in s or re.match(r"^\d\. ", s) or "Welcome to Library" in s:
            continue
        out.append(s)
    return "\n".join(out)


def setup(files):
    d = tempfile.mkdtemp(prefix="libtest_")
    for f in DATA:
        shutil.copy(os.path.join(REPO, f), d)
    for name, content in (files or {}).items():
        p = os.path.join(d, name)
        if content is None:
            if os.path.exists(p):
                os.remove(p)
        elif content == "__DIR__":
            if os.path.exists(p):
                os.remove(p)
            os.mkdir(p)
        else:
            with open(p, "w", newline="") as fh:
                fh.write(content)
    return d


def run_session(d, lines, timeout=10):
    inp = "\n".join(lines) + ("\n" if lines else "")
    p = subprocess.run([BIN], cwd=d, input=inp, capture_output=True,
                       text=True, timeout=timeout)
    return p.stdout + "\n" + p.stderr, p.returncode


def has(text, pat):
    if isinstance(pat, tuple):
        kind = pat[0]
        if kind == "re":
            return re.search(pat[1], text, re.M) is not None
        if kind == "n":
            return text.count(pat[1]) == pat[2]
    return pat in text


def show(pat):
    return pat[1] if isinstance(pat, tuple) else pat


def key_lines(text, pats):
    lines = text.splitlines()
    hits = []
    for p in pats:
        pat = show(p)
        for ln in lines:
            ok = (re.search(pat, ln) if isinstance(p, tuple) and p[0] == "re" else pat in ln)
            if ok and ln not in hits:
                hits.append(ln)
                break
    return hits


TESTS = []


def T(tid, cat, desc, sessions, exp, expect=(), absent=(), files=None,
      fc=None, fc_absent=None, custom=None, session_idx=-1, expect_rc=0):
    TESTS.append(dict(id=tid, cat=cat, desc=desc, sessions=sessions, exp=exp,
                      expect=list(expect), absent=list(absent), files=files,
                      fc=fc or {}, fc_absent=fc_absent or {}, custom=custom,
                      session_idx=session_idx, expect_rc=expect_rc))


def fmt_time(ts):
    return datetime.datetime.fromtimestamp(ts).strftime("%Y-%m-%d %H:%M:%S")


# ---------------------------------------------------------------- File loading
C = "File loading"
T("FL01", C, "Start with the sample data files", [["0"]],
  "Program starts; reports 20 books, 15 members, 6 reservations; exits normally",
  ["Data loaded: 20 book(s), 15 member(s), 6 reservation(s).", "Goodbye!"])
T("FL02", C, "Members.txt is missing", [["0"]],
  "No crash; error message; 20 books, 0 members, 0 reservations loaded",
  ["Error in Members.txt opening!", "Data loaded: 20 book(s), 0 member(s), 0 reservation(s)."],
  files={"Members.txt": None})
T("FL03", C, "All three data files are missing (first run)", [["0"]],
  "No crash; starts with an empty library",
  ["Data loaded: 0 book(s), 0 member(s), 0 reservation(s)."],
  files={"Books.txt": None, "Members.txt": None, "Reservations.txt": None})
T("FL04", C, "Books.txt has malformed lines (bad ID, missing fields, bad flag)", [["0"]],
  "The 3 bad lines are skipped with warnings; the 20 valid books still load",
  ["Data loaded: 20 book(s)", "Warning: Skipping malformed book record", "Invalid book ID", "Invalid availability flag"],
  files={"Books.txt": read("Books.txt") + "xyz|Bad Book|Author|1|\n1021|Only Three Fields|Author\n1022|Bad Flag|Author|7|\n"})
T("FL05", C, "Books.txt contains a duplicate book ID", [["0"]],
  "Duplicate line skipped with a warning; 20 books loaded",
  ["Data loaded: 20 book(s)", "Duplicate book ID 1001"],
  files={"Books.txt": read("Books.txt") + "1001|Duplicate Copy|Someone|1|\n"})
T("FL06", C, "Members.txt contains a duplicate member ID", [["0"]],
  "Duplicate line skipped with a warning; 15 members loaded",
  ["15 member(s)", "Duplicate member ID 'M001'"],
  files={"Members.txt": read("Members.txt") + "M001|Duplicate Person|\n"})
T("FL07", C, "Reservations.txt refers to a member that does not exist", [["0"]],
  "Orphaned reservation skipped with a warning; 6 reservations loaded",
  ["6 reservation(s)", "Orphaned reservation"],
  files={"Reservations.txt": read("Reservations.txt") + "M999|1001|1795100000|0|0|\n"})
T("FL08", C, "Reservations.txt has an invalid status code (9) and non-numeric data", [["0"]],
  "Both bad lines skipped with warnings; 6 reservations loaded",
  ["6 reservation(s)", "Invalid reservation status", "Invalid reservation numeric data"],
  files={"Reservations.txt": read("Reservations.txt") + "M005|1001|1795100000|0|9|\nM005|1001|abc|0|0|\n"})
T("FL09", C, "Members.txt saved with Windows line endings (CRLF)", [menu(2, "5", "M001")],
  "IDs and names are read without a hidden carriage return; M001 shown correctly",
  ["15 member(s)", "ID: M001", "Name: Alice Wong", "Borrowed Books (1)"],
  files={"Members.txt": read("Members.txt").replace("\n", "\r\n")})
T("FL10", C, "Members.txt contains blank lines", [["0"]],
  "Blank lines ignored; 15 members loaded; no warnings",
  ["15 member(s)"], absent=["Warning"],
  files={"Members.txt": "\n" + read("Members.txt").replace("\n", "\n\n")})
T("FL11", C, "Book title with an escaped pipe in Books.txt", [menu(1, "3", "pipes")],
  "Escape sequence is decoded; title is shown as 'Pipes | Escaped'",
  ["21 book(s)", "Title: Pipes | Escaped"],
  files={"Books.txt": read("Books.txt") + "1030|Pipes \\| Escaped|Author|1|\n"})

# ----------------------------------------------------------------- Persistence
C = "Persistence"
T("FP01", C, "Register a member, exit, restart: member is still there",
  [menu(2, "1", "M016", "Persist Tester"), menu(2, "5", "M016")],
  "After restart: 16 members loaded and M016 shows the saved name",
  ["16 member(s)", "Name: Persist Tester"], fc={"Members.txt": ["M016|Persist Tester|"]})
T("FP02", C, "Add a book, exit, restart: book is still there",
  [menu(1, "1", "2001", "Persistence Testing", "Tester"), menu(1, "3", "persistence")],
  "After restart: book 2001 found and available",
  ["Title: Persistence Testing", "Status: Available"], fc={"Books.txt": ["2001|Persistence Testing|Tester|1|"]})
T("FP03", C, "Borrow a book, exit, restart: loan and availability are kept",
  [menu(3, "1", "M013", "1006"), menu(2, "5", "M013")],
  "After restart: M013 still holds 1006; Books.txt marks 1006 unavailable",
  ["Book ID: 1006"],
  fc={"Books.txt": ["1006|Operating System Concepts|Abraham Silberschatz|0|"], "Members.txt": ["M013|Marcus Tam|1006|"]})
T("FP04", C, "Return a book, exit, restart: member list and availability are updated",
  [menu(3, "2", "M001", "1002"), menu(2, "5", "M001")],
  "After restart: M001 has no loans; 1002 saved as available",
  [("re", r"Borrowed Books \(0\): None")],
  fc={"Books.txt": ["Robert C. Martin|1|"]})
T("FP05", C, "Update a member name, exit, restart",
  [menu(2, "3", "M002", "Bob Chan Jr"), menu(2, "5", "M002")],
  "After restart: M002 shows the new name and keeps both loans",
  ["Name: Bob Chan Jr", "Borrowed Books (2)"], fc={"Members.txt": ["M002|Bob Chan Jr|1003,1005|"]})
T("FP06", C, "Remove a member, exit, restart",
  [menu(2, "2", "M015"), ["0"]],
  "After restart: 14 members; M015 no longer in Members.txt",
  ["14 member(s)"], fc_absent={"Members.txt": ["M015"]})
T("FP07", C, "Create a reservation, exit, restart",
  [menu(4, "1", "M013", "1002"), ["0"]],
  "After restart: 7 reservations loaded",
  ["7 reservation(s)"], fc={"Reservations.txt": ["M013|1002|"]})
T("FP08", C, "Special characters (backslash, colon, comma, apostrophe) survive save and load",
  [menu(1, "1", "2002", "Back\\slash: C++, Tips & Tricks", "O'Neil"), menu(1, "3", "tips")],
  "After restart the title is identical to what was typed",
  ["Title: Back\\slash: C++, Tips & Tricks | Author: O'Neil"],
  fc={"Books.txt": ["Back\\\\slash: C++, Tips & Tricks"]})
T("FP09", C, "Save Data menu option is available while running", [["5", "0"]],
  "Message 'All library data saved successfully.' appears twice (option 5 and Save & Exit)",
  [("n", "All library data saved successfully.", 2)])
T("FP10", C, "A second load and save cycle leaves all three saved files byte-for-byte unchanged",
  [["0"], ["0"]], "Files saved by run 2 are identical to the files saved by run 1 (they are not compared with the original sample files)",
  ["Data loaded: 20 book(s), 15 member(s)"], custom="idempotent")
T("FP11", C, "Ready-for-pickup reservation survives a restart and can be collected",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "0"],
   menu(4, "3", "M013", "1002")],
  "After restart: collect succeeds and prints a due date 14 days ahead",
  ["Reserved book collected successfully. Due date:"], custom="due14")

T("FP12", C, "A data file cannot be written on exit (Members.txt is replaced by a folder)", [["0"]],
  "Program reports the save error instead of claiming success",
  ["Error: Failed to save one or more library data files."],
  absent=["All library data saved successfully."], files={"Members.txt": "__DIR__"})

T("FP13", C, "Remove a member after collect and return, exit, restart: removal is saved",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "3", "2", "M013", "1002", "0", "2", "2", "M013", "0", "0"], ["0"]],
  "After restart: 14 members; M013 is in no data file",
  ["14 member(s)"], fc_absent={"Members.txt": ["M013"], "Reservations.txt": ["M013|"]})

# ---------------------------------------------------------- Member management
C = "Member management"
T("MM01", C, "Register a valid member", [menu(2, "1", "M016", "Test User")],
  "Member registered successfully.", ["Member registered successfully."])
T("MM02", C, "Register a duplicate member ID", [menu(2, "1", "M001", "Duplicate Person", "4")],
  "Error: already exists; member count stays 15",
  ['Member with ID "M001" already exists.', "All Members (15)"])
T("MM03", C, "Register with an ID in the wrong format, then cancel", [menu(2, "1", "ABC", "0")],
  "Invalid Member ID format message; 'Operation cancelled.'",
  ["Invalid Member ID format", "Operation cancelled."])
T("MM04", C, "ID is only the letter M (boundary: too short)", [menu(2, "1", "M", "0")],
  "Invalid Member ID format", ["Invalid Member ID format"])
T("MM05", C, "ID contains a letter after the digits (M12a)", [menu(2, "1", "M12a", "0")],
  "Invalid Member ID format", ["Invalid Member ID format"])
T("MM06", C, "Lower-case ID (m017)", [menu(2, "1", "m017", "0")],
  "Invalid Member ID format", ["Invalid Member ID format"])
T("MM07", C, "Name containing '|' is rejected, then a valid name is accepted",
  [menu(2, "1", "M017", "A|B", "Valid Name")],
  "Message that '|' is not allowed; re-prompt; registration succeeds",
  ["Character '|' is not allowed.", "Member registered successfully."])
T("MM08", C, "Empty name (just Enter), then a valid name", [menu(2, "1", "M017", "", "Valid Name")],
  "'Input cannot be empty' and re-prompt; registration succeeds",
  ["Input cannot be empty. Please try again.", "Member registered successfully."])
T("MM09", C, "Name with only spaces, then a valid name", [menu(2, "1", "M017", "   ", "Valid Name")],
  "'Input cannot be empty' and re-prompt; registration succeeds",
  ["Input cannot be empty. Please try again.", "Member registered successfully."])
T("MM10", C, "Cancel registration with 0 at the ID prompt", [menu(2, "1", "0", "4")],
  "'Operation cancelled.'; member count stays 15",
  ["Operation cancelled.", "All Members (15)"])
T("MM11", C, "Leading and trailing spaces in a name are trimmed",
  [menu(2, "1", "M016", "  Zed  ", "5", "M016")],
  "Member saved with the name 'Zed'",
  [("re", r"^Name: Zed$")])
T("MM12", C, "Spaces around the ID are trimmed", [menu(2, "1", "  M016  ", "Spacey", "5", "M016")],
  "Registered as M016 and found by ID", ["Member registered successfully.", "ID: M016"])
T("MM13", C, "Very long name (500 characters)", [menu(2, "1", "M016", "N" * 500, "5", "M016")],
  "Accepted; full name shown", ["Member registered successfully.", "Name: " + "N" * 500])
T("MM14", C, "Search / view an existing member (M002, two loans)", [menu(2, "5", "M002")],
  "Shows name Bob Chan and the two borrowed books with titles",
  ["Name: Bob Chan", "Borrowed Books (2)", "Book ID: 1003", "Book ID: 1005"])
T("MM15", C, "Search / view a member that does not exist", [menu(2, "5", "M999")],
  'Error: Member ID "M999" not found.', ['Member ID "M999" not found.'])
T("MM16", C, "Display all members", [menu(2, "4")],
  "Lists 15 members including M001 with 1 borrowed book",
  ["All Members (15)", "ID: M001 | Name: Alice Wong | Borrowed Count: 1"])
T("MM17", C, "Display all members when there are none", [menu(2, "4")],
  "No registered members.", ["No registered members."], files={"Members.txt": ""})
T("MM18", C, "Update a member name", [menu(2, "3", "M001", "Alice Wong-Lee", "5", "M001")],
  "Update message; new name shown; loan kept",
  ["Member name updated successfully.", "Name: Alice Wong-Lee", "Borrowed Books (1)"])
T("MM19", C, "Update the name of a member that does not exist", [menu(2, "3", "M999", "Nobody")],
  'Error: Member ID "M999" not found.', ['Member ID "M999" not found.'])
T("MM20", C, "Update with a name containing '|', then a valid name", [menu(2, "3", "M001", "X|Y", "Alice W")],
  "'|' rejected; re-prompt; update succeeds",
  ["Character '|' is not allowed.", "Member name updated successfully."])
T("MM21", C, "Remove a member with no loans and no reservations (M015)", [menu(2, "2", "M015", "4")],
  "Removed; member count drops to 14",
  ['Member "M015" and their reservations removed successfully.', "All Members (14)"])
T("MM22", C, "Remove a member with an outstanding loan (M001)", [menu(2, "2", "M001", "4")],
  "Rejected: still has borrowed books; count stays 15",
  ['Cannot remove member "M001" because they still have borrowed books.', "All Members (15)"])
T("MM23", C, "Remove a member that does not exist", [menu(2, "2", "M999")],
  'Error: Member ID "M999" not found.', ['Member ID "M999" not found.'])
T("MM24", C, "Remove a member who only has a waiting reservation (M012)",
  [["2", "2", "M012", "0", "4", "5", "0", "0"]],
  "Member removed together with their reservation (5 reservations remain)",
  ["removed successfully", "All Reservations (5)"])
T("MM25", C, "Remove a member after they returned every book",
  [["3", "2", "M001", "1002", "0", "2", "2", "M001", "0", "0"]],
  "Return succeeds; member has no loans, so removal succeeds",
  ["returned successfully", 'Member "M001" and their reservations removed successfully.'])

T("MM26", C, "Remove a member who borrowed and returned a book in the same session",
  [["3", "1", "M013", "1006", "2", "M013", "1006", "0", "2", "2", "M013", "0", "0"]],
  "Borrow and return succeed; member has no loans, so removal succeeds",
  ["returned successfully", 'Member "M013" and their reservations removed successfully.'])

T("MM27", C, "After a member who borrowed and returned is removed, their finished records are gone from the session list",
  [["3", "1", "M013", "1006", "2", "M013", "1006", "0", "2", "2", "M013", "0", "3", "3", "0", "0"]],
  "Member removed; session record list is empty (no record points to the deleted member)",
  ['Member "M013" and their reservations removed successfully.', "No borrow/return transactions recorded in this session."])
T("MM28", C, "Remove a member who borrowed a book in this session and has not returned it",
  [["3", "1", "M013", "1006", "0", "2", "2", "M013", "0", "0"]],
  "Rejected: still has borrowed books",
  ['Cannot remove member "M013" because they still have borrowed books.'])

T("MM29", C, "A member who collected a reserved book and still holds it cannot be removed",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "2", "2", "M013", "0", "0"]],
  "Rejected: still has borrowed books",
  ['Cannot remove member "M013" because they still have borrowed books.'])
T("MM30", C, "Remove a member after collecting and returning a reserved book; record and reservation lists still work",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "3", "2", "M013", "1002", "0", "2", "2", "M013", "0", "3", "3", "0", "4", "5", "0", "0"]],
  "Member removed; session list empty; reservation list still shown; no crash",
  ['Member "M013" and their reservations removed successfully.', "No borrow/return transactions recorded in this session.", "All Reservations ("])
T("MM31", C, "Removing a member whose ready hold has someone waiting passes the book to the next member",
  [["2", "2", "M005", "0", "4", "5", "0", "0"]],
  "M005 removed; M013 becomes READY_FOR_PICKUP; no reservation of M005 remains",
  ['Member "M005" and their reservations removed successfully.', "Member: M013 | Book ID: 1004 | Status: READY_FOR_PICKUP"],
  absent=["Member: M005 | Book ID: 1004"],
  files={"Reservations.txt": f"M005|1004|{NOW-5000}|{NOW+2*DAY}|1|\nM013|1004|{NOW-4000}|0|0|\n"})
T("MM32", C, "Removing a member whose ready hold has nobody waiting makes the book available again",
  [["2", "2", "M005", "0", "1", "5", "0", "0"]],
  "M005 removed; book 1004 is available again",
  ['Member "M005" and their reservations removed successfully.', ("re", r"ID: 1004 \|")],
  files={"Reservations.txt": f"M005|1004|{NOW-5000}|{NOW+2*DAY}|1|\n"})

# ------------------------------------------------------------ Book management
C = "Book management"
T("BK01", C, "Add a valid book", [menu(1, "1", "2001", "New Title", "New Author")],
  "Book added successfully.", ["Book added successfully."])
T("BK02", C, "Add a book with an existing ID (1001)", [menu(1, "1", "1001", "Dup", "Dup")],
  "Error: already exists", ["Book with ID 1001 already exists."])
T("BK03", C, "Add a book with a negative ID (boundary)", [menu(1, "1", "-5", "Title", "Author")],
  "Error: Book ID must be a positive integer.", ["Book ID must be a positive integer."])
T("BK04", C, "Enter 0 as book ID to cancel (boundary)", [menu(1, "1", "0")],
  "Operation cancelled.", ["Operation cancelled."])
T("BK05", C, "Non-numeric book ID, then cancel", [menu(1, "1", "abc", "0")],
  "Invalid input message and re-prompt", ["Invalid input. Please enter a valid integer.", "Operation cancelled."])
T("BK06", C, "Book ID too large for an int (99999999999), then cancel", [menu(1, "1", "99999999999", "0")],
  "Invalid input message and re-prompt", ["Invalid input. Please enter a valid integer."])
T("BK07", C, "Title containing '|' is rejected", [menu(1, "1", "2003", "A|B", "Good Title", "Author")],
  "'|' rejected; re-prompt; book added", ["Character '|' is not allowed.", "Book added successfully."])
T("BK08", C, "Remove an available book with no reservations (1006)", [menu(1, "2", "1006")],
  "Book removed successfully", ["Book ID 1006 removed successfully."])
T("BK09", C, "Remove a book that is currently borrowed (1002)", [menu(1, "2", "1002")],
  "Rejected: currently borrowed", ["currently borrowed"])
T("BK10", C, "Remove a book that does not exist", [menu(1, "2", "9999")],
  "Error: not found", ["Book ID 9999 not found."])
T("BK11", C, "Search by title keyword, lower case", [menu(1, "3", "algorithms")],
  "Case-insensitive match: books 1001 and 1008", ["ID: 1001", "ID: 1008"])
T("BK12", C, "Search with no match", [menu(1, "3", "zzzzzz")],
  "No matching books found.", ["No matching books found."])
T("BK13", C, "Display available books", [menu(1, "5")],
  "Lists 1006; does not list borrowed book 1002", [("re", r"ID: 1006 \|")], absent=[("re", r"ID: 1002 \|")])

T("BK14", C, "Remove a book that was borrowed and returned earlier in the same run (documents known limitation, section 4.3)",
  [["3", "1", "M013", "1006", "2", "M013", "1006", "0", "1", "2", "1006", "0", "0"]],
  "Currently refused: the book is still referenced by a finished borrow record",
  ["Cannot remove book ID 1006 because it is referenced by a borrowing record."])
T("BK15", C, "Remove an available book whose only reservation was cancelled (documents known limitation, section 4.3)",
  [["1", "2", "1006", "0", "0"]],
  "Currently refused: the book is still referenced by a reservation record",
  ["Cannot remove book ID 1006 because it is referenced by a reservation record."],
  files={"Reservations.txt": f"M005|1006|{NOW-1000}|0|3|\n"})

# --------------------------------------------------------- Borrow and return
C = "Borrow and return"
T("BR01", C, "Borrow an available book (M013, 1006)", [menu(3, "1", "M013", "1006")],
  "Success message with the member name and a due date",
  ['Book "Operating System Concepts" borrowed by Marcus Tam. Due date:'])
T("BR02", C, "Borrow a book that is already borrowed (1002)", [menu(3, "1", "M013", "1002")],
  "Rejected: currently unavailable; suggests reserving", ["Book ID 1002 is currently unavailable."])
T("BR03", C, "Borrow with a member that does not exist", [menu(3, "1", "M999", "1006")],
  "Error: member not found", ['Member ID "M999" not found.'])
T("BR04", C, "Borrow a book that does not exist", [menu(3, "1", "M013", "9999")],
  "Error: book not found", ["Book ID 9999 not found."])
T("BR05", C, "Return a borrowed book (M001, 1002)", [menu(3, "2", "M001", "1002")],
  'Book "..." returned successfully.', ["returned successfully."])
T("BR06", C, "Return a book the member did not borrow (M002, 1002)", [menu(3, "2", "M002", "1002")],
  "Error: member has not borrowed that book", ['Member "M002" has not borrowed book ID 1002.'])
T("BR07", C, "Returned book can be borrowed by another member",
  [["3", "2", "M001", "1002", "1", "M013", "1002", "0", "0"]],
  "Return then borrow both succeed", ["returned successfully.", "borrowed by Marcus Tam."])
T("BR08", C, "One member borrows two different books", [["3", "1", "M013", "1006", "1", "M013", "1009", "0", "2", "5", "M013", "0", "0"]],
  "Both loans succeed; member details show 2 books", ["Borrowed Books (2)", "Book ID: 1006", "Book ID: 1009"])
T("BR09", C, "Session borrow records are listed after a borrow", [menu(3, "1", "M013", "1006", "3")],
  "Record shown for member M013", [("re", r"Member: M013")])
T("BR10", C, "Session borrow records when nothing happened", [menu(3, "3")],
  "No transactions message", ["No borrow/return transactions recorded in this session."])
T("BR11", C, "Due date is 14 days after the borrow time", [menu(3, "1", "M013", "1006")],
  "Due date is borrow time + 14 days (within 2 minutes)", ["Due date:"], custom="due14")

# ---------------------------------------------------------------- Reservations
C = "Reservations"
T("RS01", C, "Reserve a borrowed book (M013, 1002)", [menu(4, "1", "M013", "1002")],
  "Reservation created", ["Reservation created for Book ID 1002"])
T("RS02", C, "Reserve a book that is available (1006)", [menu(4, "1", "M013", "1006")],
  "Rejected: book is available", ["Could not reserve book"])
T("RS03", C, "Reserve the same book twice with the same member", [menu(4, "1", "M013", "1002", "1", "M013", "1002")],
  "First succeeds, second rejected",
  [("n", "Reservation created for Book ID 1002", 1), "Could not reserve book"])
T("RS04", C, "Reserve with a member that does not exist", [menu(4, "1", "M999", "1002")],
  "Error: member not found", ['Member ID "M999" not found.'])
T("RS05", C, "Reserve a book that does not exist", [menu(4, "1", "M013", "9999")],
  "Error: book not found", ["Book ID 9999 not found."])
T("RS06", C, "Cancel a waiting reservation (M012, 1003)", [menu(4, "2", "M012", "1003")],
  "Reservation cancelled successfully.", ["Reservation cancelled successfully."])
T("RS07", C, "Cancel a reservation that does not exist", [menu(4, "2", "M013", "1003")],
  "Error: no active reservation", ["No active reservation found for this member and book."])
T("RS08", C, "Cancel, then reserve again", [menu(4, "1", "M013", "1002", "2", "M013", "1002", "1", "M013", "1002")],
  "Reservation created twice, cancelled once",
  [("n", "Reservation created for Book ID 1002", 2), "Reservation cancelled successfully."])
T("RS09", C, "Returning a book makes the first waiting member READY (FIFO)",
  [["3", "2", "M002", "1003", "0", "4", "5", "0", "0"]],
  "M012 (first in queue) becomes READY_FOR_PICKUP; M008 stays WAITING",
  ["Member: M012 | Book ID: 1003 | Status: READY_FOR_PICKUP", "Member: M008 | Book ID: 1003 | Status: WAITING"])
T("RS10", C, "A member who is not first in the queue cannot collect",
  [["3", "2", "M002", "1003", "0", "4", "3", "M008", "1003", "0", "0"]],
  "Error: not ready for pickup", ["Reservation is not ready for pickup or does not exist."])
T("RS11", C, "Collect while the reservation is still WAITING", [menu(4, "3", "M012", "1003")],
  "Error: not ready for pickup", ["Reservation is not ready for pickup or does not exist."])
T("RS12", C, "Reserve, return, then collect (full life cycle)",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "2", "5", "M013", "0", "0"]],
  "Collect succeeds and prints a due date 14 days ahead; member now holds 1002",
  ["Reserved book collected successfully. Due date:", "Book ID: 1002"], custom="due14")
T("RS13", C, "Pickup deadline is 3 days after the book becomes ready",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "5", "0", "0"]],
  "Deadline = ready time + 3 days (within 2 minutes)",
  [("re", r"^Member: M013 \| Book ID: 1002 \| Status: READY_FOR_PICKUP.*")], custom="pickup3")
T("RS14", C, "Cancelling a READY reservation promotes the next waiting member",
  [menu(4, "2", "M005", "1004", "5")],
  "M005 CANCELLED; M013 becomes READY_FOR_PICKUP",
  ["Reservation cancelled successfully.", "Member: M005 | Book ID: 1004 | Status: CANCELLED",
   "Member: M013 | Book ID: 1004 | Status: READY_FOR_PICKUP"],
  files={"Reservations.txt": f"M005|1004|{NOW-5000}|{NOW+2*DAY}|1|\nM013|1004|{NOW-4000}|0|0|\n"})
T("RS15", C, "Expiry boundary at load: deadline 1 s ago expires, deadline in 1 h stays READY",
  [menu(4, "5")],
  "M002 EXPIRED; M005 READY_FOR_PICKUP",
  ["Member: M002 | Book ID: 1001 | Status: EXPIRED", "Member: M005 | Book ID: 1004 | Status: READY_FOR_PICKUP"],
  files={"Reservations.txt": f"M002|1001|{NOW-9000}|{NOW-1}|1|\nM005|1004|{NOW-9000}|{NOW+3600}|1|\n"})
T("RS16", C, "Collect after the pickup deadline has passed", [menu(4, "3", "M002", "1001")],
  "Rejected: not ready for pickup (reservation expired)",
  ["Reservation is not ready for pickup or does not exist."],
  files={"Reservations.txt": f"M002|1001|{NOW-9000}|{NOW-1}|1|\n"})
T("RS17", C, "Run 'Check & Expire Overdue Reservations'", [menu(4, "4")],
  "Confirmation message", ["Checked and updated expired reservations."])
T("RS18", C, "Display reservations when there are none", [menu(4, "5")],
  "No reservations found.", ["No reservations found."], files={"Reservations.txt": ""})

T("RS19", C, "An expired ready hold is passed to the next waiting member",
  [menu(4, "5")],
  "M002 EXPIRED; M013 (next in queue) becomes READY_FOR_PICKUP",
  ["Member: M002 | Book ID: 1001 | Status: EXPIRED", "Member: M013 | Book ID: 1001 | Status: READY_FOR_PICKUP"],
  files={"Reservations.txt": f"M002|1001|{NOW-9000}|{NOW-1}|1|\nM013|1001|{NOW-8000}|0|0|\n"})
T("RS20", C, "An expired ready hold with nobody waiting releases the book",
  [menu(1, "5")],
  "Book 1004 is available again",
  [("re", r"ID: 1004 \|")],
  files={"Reservations.txt": f"M005|1004|{NOW-9000}|{NOW-1}|1|\n"})

T("RS21", C, "After collecting a reservation the session record shows real borrow and due dates",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "3", "3", "0", "0"]],
  "Record for M013 / 1002 shows a borrow date and a due date (no N/A)",
  [("re", r"^Member: M013 \| Book ID: 1002 \| Borrowed: \d{4}-\d\d-\d\d \d\d:\d\d:\d\d \| Due: \d{4}-\d\d-\d\d \d\d:\d\d:\d\d")],
  absent=[("re", r"Member: M013 \| Book ID: 1002 \| Borrowed: N/A")])

T("RS22", C, "A book collected from a reservation can be returned and then borrowed by another member",
  [["4", "1", "M013", "1002", "0", "3", "2", "M001", "1002", "0", "4", "3", "M013", "1002", "0", "3", "2", "M013", "1002", "1", "M002", "1002", "0", "0"]],
  "Return succeeds; the next member can borrow the book",
  [("n", "returned successfully.", 2), "borrowed by Bob Chan."])

# ------------------------------------------------------------ Input validation
C = "Menu input validation"
T("IV01", C, "Main menu: letters instead of a number", [["abc", "0"]],
  "Invalid input message; menu shown again", ["Invalid input. Please enter a valid integer."])
T("IV02", C, "Main menu: out-of-range number (9)", [["9", "0"]],
  "Invalid option. Please select 0-5.", ["Invalid option. Please select 0-5."])
T("IV03", C, "Main menu: negative number (-1)", [["-1", "0"]],
  "Invalid option. Please select 0-5.", ["Invalid option. Please select 0-5."])
T("IV04", C, "Main menu: decimal number (1.5)", [["1.5", "0"]],
  "Invalid input message", ["Invalid input. Please enter a valid integer."])
T("IV05", C, "Main menu: number followed by text (1abc)", [["1abc", "0"]],
  "Invalid input message", ["Invalid input. Please enter a valid integer."])
T("IV06", C, "Main menu: empty line", [["", "0"]],
  "Invalid input message", ["Invalid input. Please enter a valid integer."])
T("IV07", C, "Main menu: number too large for an int (99999999999)", [["99999999999", "0"]],
  "Invalid input message", ["Invalid input. Please enter a valid integer."])
T("IV08", C, "Main menu: number with surrounding spaces ( 2 )", [[" 2 ", "4", "0", "0"]],
  "Accepted as option 2 (Member Management); member list can be displayed", ["All Members (15)"])
T("IV09", C, "Main menu: a 10,000-character line", [["x" * 10000, "0"]],
  "Invalid input message; program keeps running", ["Invalid input. Please enter a valid integer.", "Goodbye!"])
T("IV10", C, "Member menu: invalid option (9)", [["2", "9", "0", "0"]],
  "Invalid option. Please select 0-5.", ["Invalid option. Please select 0-5."])
T("IV11", C, "Borrow menu: invalid option (9)", [["3", "9", "0", "0"]],
  "Invalid option. Please select 0-3.", ["Invalid option. Please select 0-3."])
T("IV12", C, "Input stream ends (Ctrl+D) at the main menu", [[]],
  "No endless loop; data saved and program exits", ["All library data saved successfully.", "Goodbye!"])
T("IV13", C, "Input stream ends (Ctrl+D) inside the member menu", [["2"]],
  "No endless loop; program leaves the menu, saves and exits", ["Goodbye!"])
T("IV14", C, "Save & Exit writes the data files", [["0"]],
  "Message shown; the three data files exist", ["All library data saved successfully."],
  custom="files_exist")


# ------------------------------------------------------------------- Runner
def run_all():
    results = []
    for t in TESTS:
        d = setup(t["files"])
        outs, rcs, raws = [], [], []
        status, note = "PASS", ""
        try:
            for i, s in enumerate(t["sessions"]):
                if t["custom"] == "idempotent" and i == 1:
                    snap = {f: open(os.path.join(d, f), newline="").read() for f in DATA}
                raw, rc = run_session(d, s)
                raws.append(raw)
                outs.append(clean(raw))
                rcs.append(rc)
        except subprocess.TimeoutExpired:
            status, note = "FAIL", "program did not finish (timeout)"
            outs.append("")
        text = outs[t["session_idx"]] if outs else ""
        problems = []
        if status == "PASS":
            for p in t["expect"]:
                if not has(text, p):
                    problems.append("missing: " + show(p))
            for p in t["absent"]:
                if has(text, p):
                    problems.append("unexpected: " + show(p))
            if any(rc != t["expect_rc"] for rc in rcs):
                problems.append("exit code " + str(rcs))
            for f, subs in t["fc"].items():
                content = open(os.path.join(d, f), newline="").read()
                for s in subs:
                    if s not in content:
                        problems.append(f"{f} lacks: {s}")
            for f, subs in t["fc_absent"].items():
                content = open(os.path.join(d, f), newline="").read()
                for s in subs:
                    if s in content:
                        problems.append(f"{f} still contains: {s}")
            if t["custom"] == "idempotent":
                for f in DATA:
                    if open(os.path.join(d, f), newline="").read() != snap[f]:
                        problems.append(f"{f} changed")
            if t["custom"] == "files_exist":
                for f in DATA:
                    if not os.path.exists(os.path.join(d, f)):
                        problems.append(f"{f} missing")
            if t["custom"] == "due14":
                m = re.search(r"Due date: (\d{4}-\d\d-\d\d \d\d:\d\d:\d\d)", text)
                if not m:
                    problems.append("no due date")
                else:
                    due = datetime.datetime.strptime(m.group(1), "%Y-%m-%d %H:%M:%S")
                    diff = (due - datetime.datetime.now()).total_seconds() - 14 * DAY
                    if abs(diff) > 120:
                        problems.append(f"due date off by {diff:.0f}s")
            if t["custom"] == "pickup3":
                m = re.search(r"Member: M013 \| Book ID: 1002 \| Status: READY_FOR_PICKUP \| Reserved: [^|]+\| Pickup Deadline: (\d{4}-\d\d-\d\d \d\d:\d\d:\d\d)", text)
                if not m:
                    problems.append("no pickup deadline")
                else:
                    dl = datetime.datetime.strptime(m.group(1), "%Y-%m-%d %H:%M:%S")
                    diff = (dl - datetime.datetime.now()).total_seconds() - 3 * DAY
                    if abs(diff) > 120:
                        problems.append(f"deadline off by {diff:.0f}s")
        if problems:
            status = "FAIL"
            note = "; ".join(problems)
        hits = key_lines(text, t["expect"])
        due_only = bool(problems) and all(p == "no due date" or p.startswith("due date off") for p in problems)
        if status == "FAIL" and t["custom"] == "due14" and due_only:
            due_line = next((l for l in text.splitlines() if "Due date:" in l), "(no due date line)")
            what = ("the reserved book was collected after the restart" if len(t["sessions"]) > 1
                    else "the reserved book was collected and the member holds it")
            actual = ("Collect check: PASS: " + what + " ⏎ Due-date check: FAIL: program printed \"" + due_line + "\"")
            note = "no valid due date printed (see DEF-02)"
        elif status == "FAIL":
            boiler = ("All library data saved", "Goodbye", "Data loaded")
            tail = [l for l in text.splitlines() if not l.startswith(boiler)][-2:]
            actual = " ⏎ ".join(hits + [l for l in tail if l not in hits])
            note = note.replace("missing: ", "expected output not found: ").replace("no due date", "no valid due date printed")
        else:
            lines_ = list(hits) if hits else ["(as expected)"]
            for f, subs in t["fc"].items():
                for sub in subs:
                    lines_.append(f"File check: {f} contains {sub}")
            for f, subs in t["fc_absent"].items():
                for sub in subs:
                    lines_.append(f"File check: {f} no longer contains {sub}")
            if t["custom"] == "idempotent":
                lines_.append("File check: Books.txt, Members.txt and Reservations.txt saved by run 2 are identical to those saved by run 1")
            if t["custom"] == "files_exist":
                lines_.append("File check: Books.txt, Members.txt and Reservations.txt exist after exit")
            actual = " ⏎ ".join(lines_)
        results.append(dict(id=t["id"], cat=t["cat"], desc=t["desc"],
                            sessions=t["sessions"], exp=t["exp"], status=status,
                            actual=actual, note=note))
        shutil.rmtree(d, ignore_errors=True)
    return results


if __name__ == "__main__":
    res = run_all()
    npass = sum(r["status"] == "PASS" for r in res)
    for r in res:
        print(f'{r["id"]:6} {r["status"]}  {r["desc"]}')
        if r["status"] == "FAIL":
            print("       ->", r["actual"][:400])
    print(f"\nSystem tests: {len(res)}   passed: {npass}   failed: {len(res)-npass}")
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "results.json")
    with open(out, "w") as fh:
        json.dump(res, fh, indent=1)
