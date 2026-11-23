CXX = g++
CXXFLAGS = -pedantic-errors -std=c++11 -Wall

TARGET = library_system
SRCS = main.cpp Library.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp FileManager.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Library.h Book.h Member.h BorrowReturn.h Reservation.h FileManager.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Library.o: Library.cpp Library.h Book.h Member.h BorrowReturn.h Reservation.h FileManager.h
	$(CXX) $(CXXFLAGS) -c Library.cpp

Book.o: Book.cpp Book.h
	$(CXX) $(CXXFLAGS) -c Book.cpp

Member.o: Member.cpp Member.h
	$(CXX) $(CXXFLAGS) -c Member.cpp

BorrowReturn.o: BorrowReturn.cpp BorrowReturn.h Book.h Member.h
	$(CXX) $(CXXFLAGS) -c BorrowReturn.cpp

Reservation.o: Reservation.cpp Reservation.h Book.h Member.h
	$(CXX) $(CXXFLAGS) -c Reservation.cpp

FileManager.o: FileManager.cpp FileManager.h Book.h Member.h Reservation.h
	$(CXX) $(CXXFLAGS) -c FileManager.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean