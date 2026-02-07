#include <iostream>
#include <format>
#include <cctype>
#include <string>
#include <vector>
#include <limits>
#include "loan.h"
#include "student.h"
#include "book.h"


using std::cout;
using std::cin;
using std::format;

std::vector<Loan> loans;


void Loan::displayLoanData() const {
	std::cout << "\n--------------------------------\n";
	std::cout << "Student ID: " << studentID << "\n";
	std::cout << "Book ID: " << bookID << "\n";
	std::cout << "Date: " << date << "\n";
	}


void listLoans(const std::vector<Student>& students,
	const std::vector<Book>& books) {

	if (loans.empty()) {
		cout << "No books are currently borrowed.\n";
		return;
	}

	for (const Loan& loan : loans) {
		std::string studentName = "Unknown";
		std::string bookTitle = "Unknown";


		for (const Student& s : students) {
			if (s.id == loan.studentID) {
				studentName = s.name;
				break;
			}
		}

		for (const Book& book : books) {
			if (book.id == loan.bookID) {
				bookTitle = book.title;
				break;
			}
		}

		cout << studentName << " borrowed \"" << bookTitle << "\" on " << loan.date << "\n";
	}
}



void loadLoans(sqlite3* db) {
	loans.clear();

	const char* sql = "SELECT student_id, book_id, date FROM Loans;";

	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to load loans\n";
		return;
	}

	while (sqlite3_step(stmt) == SQLITE_ROW) {
		int studentID = sqlite3_column_int(stmt, 0);
		int bookID = sqlite3_column_int(stmt, 1);

		const unsigned char* text = sqlite3_column_text(stmt, 2);
		std::string date = text ? reinterpret_cast<const char*>(text) : "";

		loans.push_back(Loan(studentID, bookID, date));
	}

	sqlite3_finalize(stmt);
}

bool studentHasActiveLoans(sqlite3* db, int studentID) {
	const char* sql = "SELECT COUNT(*) FROM Loans WHERE student_id = ?;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare sql statement\n";
		return true;
	}

	sqlite3_bind_int(stmt, 1, studentID);

	sqlite3_step(stmt);

	int count = sqlite3_column_int(stmt, 0);

	sqlite3_finalize(stmt);

	return count > 0;
}


bool bookIsBorrowed(sqlite3* db, int bookID) {

	const char* sql = "SELECT COUNT(*) FROM Loans WHERE book_id = ?;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare sql statement\n";
		return true;
	}

	sqlite3_bind_int(stmt, 1, bookID);

	sqlite3_step(stmt);

	int count = sqlite3_column_int(stmt, 0);

	sqlite3_finalize(stmt);

	return count > 0;

}