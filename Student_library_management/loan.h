#pragma once
#include <string>
#include <vector>
#include "student.h"
#include "book.h"
#include "sqlite3.h"


struct Loan {
	int studentID;
	int bookID;
	std::string date;

	Loan(int studentID, int bookID, std::string date)
		: studentID(studentID), bookID(bookID), date(date)
	{
	}

	void displayLoanData() const;
};

extern std::vector<Loan> loans;


void borrowBook(sqlite3* db,std::vector<Book>& books, const std::vector<Student>& students);
void returnBook(sqlite3* db, std::vector<Book>& books);
void listLoans(const std::vector<Student>& students,
	const std::vector<Book>& books);
void loadLoans(sqlite3* db);
bool bookIsBorrowed(sqlite3* db, int bookID);
bool studentHasActiveLoans(sqlite3* db, int studentID);