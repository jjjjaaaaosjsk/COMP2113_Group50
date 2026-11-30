#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>

#include "Library.h"
#include "Member.h"

namespace {
    int passed = 0;
    int failed = 0;

    void check(const std::string& id, const std::string& description, bool condition)
    {
        if (condition) {
            ++passed;
            std::cout << "[PASS] " << id << ": " << description << '\n';
        } else {
            ++failed;
            std::cout << "[FAIL] " << id << ": " << description << '\n';
        }
    }

    // Capture console output from Library methods so their messages can be checked.
    std::string captureOutput(const std::function<void()>& action)
    {
        std::ostringstream captured;
        std::streambuf* oldBuffer = std::cout.rdbuf(captured.rdbuf());
        action();
        std::cout.rdbuf(oldBuffer);
        return captured.str();
    }

    void testMemberClass()
    {
        std::cout << "\n=== Member class tests ===\n";
        Member member("M001", "Alice Wong");

        check("MEM01", "constructor stores member ID", member.getMemberID() == "M001");
        check("MEM02", "constructor stores member name", member.getName() == "Alice Wong");
        check("MEM03", "new member has no borrowed books", !member.hasBorrowedBooks());
        check("MEM04", "new member has an empty borrowed-book list", member.getBorrowedBooks().empty());

        member.setName("Alice Chan");
        check("MEM05", "setName updates the member name", member.getName() == "Alice Chan");
        check("MEM06", "setName does not change the member ID", member.getMemberID() == "M001");

        Member defaultMember;
        check("MEM07", "default constructor creates an empty ID", defaultMember.getMemberID().empty());
        check("MEM08", "default constructor creates an empty name", defaultMember.getName().empty());
    }

    void testAddMember()
    {
        std::cout << "\n=== Register member tests ===\n";
        Library library;

        check("ADD01", "register a valid member", library.addMember("M001", "Alice Wong"));
        check("ADD02", "register a second member", library.addMember("M002", "Bob Chan"));
        check("ADD03", "reject a duplicate member ID", !library.addMember("M001", "Another Person"));
        check("ADD04", "reject an empty member ID", !library.addMember("", "No ID"));
        check("ADD05", "reject a whitespace-only member ID", !library.addMember("   \t", "No ID"));
        check("ADD06", "reject an empty member name", !library.addMember("M003", ""));
        check("ADD07", "reject a whitespace-only member name", !library.addMember("M003", "  \t\n"));
        check("ADD08", "reject a pipe character in member ID", !library.addMember("M|004", "Pipe ID"));
        check("ADD09", "reject a pipe character in member name", !library.addMember("M004", "Pipe|Name"));
        check("ADD10", "allow a name containing ordinary spaces", library.addMember("M005", "Mary Jane Watson"));
    }

    void testUpdateMember()
    {
        std::cout << "\n=== Update member tests ===\n";
        Library library;
        library.addMember("M010", "Original Name");

        check("UPD01", "update an existing member name", library.updateMemberName("M010", "Updated Name"));
        check("UPD02", "reject update for a nonexistent member", !library.updateMemberName("M999", "Nobody"));
        check("UPD03", "reject an empty replacement name", !library.updateMemberName("M010", ""));
        check("UPD04", "reject a whitespace-only replacement name", !library.updateMemberName("M010", "   "));
        check("UPD05", "reject a pipe in the replacement name", !library.updateMemberName("M010", "Bad|Name"));
        check("UPD06", "allow updating a member to the same name", library.updateMemberName("M010", "Updated Name"));

        const std::string details = captureOutput([&library]() {
            library.displayMemberDetails("M010");
        });
        check("UPD07", "updated name appears in member details", details.find("Name: Updated Name") != std::string::npos);
        check("UPD08", "member ID remains unchanged after name update", details.find("ID: M010") != std::string::npos);
    }

    void testRemoveMember()
    {
        std::cout << "\n=== Remove member tests ===\n";
        Library library;
        library.addMember("M020", "Removable Member");
        library.addMember("M021", "Member With Loan");
        library.addBook(2001, "Test Book", "Test Author");

        check("DEL01", "remove an existing member with no loans", library.removeMember("M020"));
        check("DEL02", "cannot remove the same member twice", !library.removeMember("M020"));
        check("DEL03", "cannot remove a nonexistent member", !library.removeMember("M999"));

        check("DEL04", "member can borrow a book", library.borrowBook("M021", 2001));
        check("DEL05", "cannot remove a member with an outstanding loan", !library.removeMember("M021"));
        check("DEL06", "member can return the borrowed book", library.returnBook("M021", 2001));

        // Expected behaviour: a member with no outstanding loans can be removed.
        // This currently exposes a defect: Library::removeMember also blocks removal
        // when any historical BorrowReturn_record still points to the member.
        check("DEL07", "remove member after all books have been returned", library.removeMember("M021"));
    }

    void testMemberDisplay()
    {
        std::cout << "\n=== Member display tests ===\n";
        Library emptyLibrary;
        const std::string emptyList = captureOutput([&emptyLibrary]() {
            emptyLibrary.displayAllMembers();
        });
        check("DSP01", "empty member list displays an appropriate message",
              emptyList.find("No registered members.") != std::string::npos);

        Library library;
        library.addMember("M030", "Display Tester");
        library.addBook(3001, "Display Book", "Display Author");
        library.borrowBook("M030", 3001);

        const std::string allMembers = captureOutput([&library]() {
            library.displayAllMembers();
        });
        check("DSP02", "display all members includes the registered ID", allMembers.find("M030") != std::string::npos);
        check("DSP03", "display all members includes the registered name", allMembers.find("Display Tester") != std::string::npos);
        check("DSP04", "display all members shows the borrowed count", allMembers.find("Borrowed Count: 1") != std::string::npos);

        const std::string details = captureOutput([&library]() {
            library.displayMemberDetails("M030");
        });
        check("DSP05", "member details show the member ID", details.find("ID: M030") != std::string::npos);
        check("DSP06", "member details show the member name", details.find("Name: Display Tester") != std::string::npos);
        check("DSP07", "member details show the borrowed book", details.find("3001") != std::string::npos);

        const std::string missing = captureOutput([&library]() {
            library.displayMemberDetails("M999");
        });
        check("DSP08", "missing member details display a not-found message",
              missing.find("not found") != std::string::npos);
    }
}

int main()
{
    testMemberClass();
    testAddMember();
    testUpdateMember();
    testRemoveMember();
    testMemberDisplay();

    std::cout << "\n========== Member Management Test Summary ==========" << '\n';
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << (passed + failed) << '\n';

    return failed == 0 ? 0 : 1;
}
