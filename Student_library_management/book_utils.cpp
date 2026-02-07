#include <iostream>
#include <format>
#include <cctype>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include "book.h"
#include "student.h"
#include "loan.h"
#include "sqlite3.h"

using std::cout;
using std::cin;
using std::format;


void Book::displayBookData() const {
	std::cout << "\n--------------------------------\n";
	std::cout << "ID: " << id << "\n";
	std::cout << "Title: " << title << "\n";
	std::cout << "Author: " << author << "\n";
	std::cout << "Year: " << year << "\n";
	std::cout << "Available: " << (available ? "Yes" : "No") << "\n";
	}


void loadBooks(sqlite3* db, std::vector<Book>& books) {
	books.clear();

	const char* sql = "SELECT * FROM Books";
	sqlite3_stmt* stmt;


	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to load students\n";
		return;
	}

	while (sqlite3_step(stmt) == SQLITE_ROW) {
		int id = sqlite3_column_int(stmt, 0);
		std::string title = (const char*)sqlite3_column_text(stmt, 1);
		std::string author = (const char*)sqlite3_column_text(stmt, 2);
		int year = sqlite3_column_int(stmt, 3);
		int available = sqlite3_column_int(stmt, 4);


		books.push_back(Book(id, title, author, year, available));
	}
	sqlite3_finalize(stmt);
}


void addBook(sqlite3* db, std::vector<Book>& books) {
	int id, year;
	std::string title, author;
	bool available;

	cout << "ID of the book: ";
	cin >> id;
	
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	cout << "Title of the book: ";
	std::getline(cin, title);

	cout << "Author of the book: ";
	std::getline(cin,author);

	cout << "Year of the book: ";
	cin >> year;

	cout << "Is book available? ";
	cin >> available;

	const char* sql = "INSERT INTO Books (id,title,author,year,available) VALUES (?, ?, ?, ?, ?);";

	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare insert\n";
		return;
	}

	sqlite3_bind_int(stmt, 1, id);
	sqlite3_bind_text(stmt, 2, title.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_text(stmt, 3, author.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 4, year);
	sqlite3_bind_int(stmt, 5, available);

	int rc = sqlite3_step(stmt);
	if (rc != SQLITE_DONE) {
		std::cout << "Insert failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(stmt);
		return;
	}


	sqlite3_finalize(stmt);

	books.push_back(Book(id, title, author, year, available));
	cout << "Book was added successfully!";

}

void listBooks(const std::vector<Book>& books) {
	for (const Book& book : books) {
		book.displayBookData();
	}
}

bool bookExists(const std::vector<Book>& books, int id) {
	for (const Book& b : books) {
		if (b.id == id)
			return true;
	}
	return false;
}


void borrowBook(sqlite3* db, std::vector<Book>& books, const std::vector<Student>& students) {
	int bookID, studentID;
	std::string date;


	cout << "What is a student ID? ";
	cin >> studentID;

	if (!studentExists(students, studentID)) {
		cout << "Student doesn't exist. \n";
		return;
	}

	cout << "Which book you'd like to borrow? Put the ID: ";
	cin >> bookID;


	for (Book& book : books) {
		if (book.id == bookID) {
			if (!book.available) {
				cout << "This book is already borrowed.";
				return;
				}

					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
					cout << "Enter the date: ";
					std::getline(cin, date);
					
					
					sqlite3_exec(db, "BEGIN;", nullptr, nullptr, nullptr);


					// Insert new loan
					const char* insertSQL = "INSERT INTO Loans (student_id, book_id, date) VALUES (?, ?, ?);";
					sqlite3_stmt* insertstmt;

					if (sqlite3_prepare_v2(db, insertSQL, -1, &insertstmt, nullptr) != SQLITE_OK) {
						std::cout << "Failed to prepare insert\n";
						sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
						return;
					}
					sqlite3_bind_int(insertstmt, 1, studentID);
					sqlite3_bind_int(insertstmt, 2, bookID);
					sqlite3_bind_text(insertstmt, 3, date.c_str(), -1, SQLITE_TRANSIENT);


					if (sqlite3_step(insertstmt) != SQLITE_DONE) {
						std::cout << "Loan insert failed: " << sqlite3_errmsg(db) << "\n";
						sqlite3_finalize(insertstmt);
						sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
						return;
					}

					sqlite3_finalize(insertstmt);

					// Update book availability
					const char* updateSQL = "UPDATE Books SET available = 0 WHERE id = ?;";
					sqlite3_stmt* updatestmt;

					if (sqlite3_prepare_v2(db, updateSQL, -1, &updatestmt, nullptr) != SQLITE_OK) {
						std::cout << "Failed to prepare book update\n";
						sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
						return;
					}

					sqlite3_bind_int(updatestmt, 1, bookID);

					if (sqlite3_step(updatestmt) != SQLITE_DONE) {
						std::cout << "Book update failed: " << sqlite3_errmsg(db) << "\n";
						sqlite3_finalize(updatestmt);
						sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
						return;
					}

					sqlite3_finalize(updatestmt);

					// Commit

					sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);

					book.available = false;

					cout << format("You borrowed this book {}", book.title);

					cout << "Book borrowed successfully.\n";
					return;
				}
			}
		cout << "Book was not found.\n";
}



void returnBook(sqlite3* db, std::vector<Book>& books)
{
	int bookID;
	std::cout << "Book ID to return: ";
	std::cin >> bookID;

	sqlite3_exec(db, "BEGIN;", nullptr, nullptr, nullptr);

	// ---- DELETE LOAN ----
	const char* deleteSQL =
		"DELETE FROM Loans WHERE book_id = ?;";

	sqlite3_stmt* deleteStmt;
	if (sqlite3_prepare_v2(db, deleteSQL, -1, &deleteStmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare loan delete\n";
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	sqlite3_bind_int(deleteStmt, 1, bookID);

	if (sqlite3_step(deleteStmt) != SQLITE_DONE) {
		std::cout << "Loan deletion failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(deleteStmt);
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	int rowsDeleted = sqlite3_changes(db);
	sqlite3_finalize(deleteStmt);

	if (rowsDeleted == 0) {
		std::cout << "This book is not currently borrowed.\n";
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	// ---- UPDATE BOOK AVAILABILITY ----
	const char* updateSQL =
		"UPDATE Books SET available = 1 WHERE id = ?;";

	sqlite3_stmt* updateStmt;
	if (sqlite3_prepare_v2(db, updateSQL, -1, &updateStmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare book update\n";
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	sqlite3_bind_int(updateStmt, 1, bookID);

	if (sqlite3_step(updateStmt) != SQLITE_DONE) {
		std::cout << "Book update failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(updateStmt);
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	sqlite3_finalize(updateStmt);

	sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);

	// ---- UPDATE MEMORY ----
	for (Book& book : books) {
		if (book.id == bookID) {
			book.available = true;
			break;
		}
	}

	std::cout << "Book returned successfully.\n";
}


void editBook(std::vector<Book>& books) {
	int bookID;
	std::string newTitle;
	std::string newAuthor;
	int newYear;
	bool newAvailable = true;

	cout << "Which Book ID you want to edit?";
	cin >> bookID;

	for (Book& book : books) {
		if (book.id == bookID) {

			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << "Enter new title of the book: ";
			std::getline(cin,newTitle);
			book.title = newTitle;

			cout << "Enter new author of the book: ";
			std::getline(cin,newAuthor);
			book.author = newAuthor;

			cout << "Enter new year of the book: ";
			cin >> newYear;
			book.year = newYear;

			cout << "Is this book available?";
			cin >> newAvailable;
			book.available = newAvailable;

			cout << format("Book ID {} was edit", bookID);
			return;
		}
	}
	cout << "Book was not found.\n";
}

void deleteBook(sqlite3* db, std::vector<Book>& books) {
	int bookID;
	cout << "Which book ID you'd like to delete?";
	cin >> bookID;

	// check if book exists
	if (!bookExists(books, bookID)) {
		cout << "Book with this ID doesn't exist";
		return;
	}

	// check if book is borrowed

	if (bookIsBorrowed(db, bookID)) {
		cout << "Book is currently borrowed. Can't be deleted";
		return;
	}


	sqlite3_exec(db, "BEGIN;", nullptr, nullptr, nullptr);

	const char* sql = "DELETE FROM Books WHERE id = ?;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare book deletion\n";
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	sqlite3_bind_int(stmt, 1, bookID);

	if (sqlite3_step(stmt) != SQLITE_DONE) {
		std::cout << "Book deletion failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(stmt);
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	int rowsDeleted = sqlite3_changes(db);
	sqlite3_finalize(stmt);

	sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);

	books.erase(
		std::remove_if(
			books.begin(),
			books.end(),
			[bookID](const Book& b) {return b.id == bookID; }
		),
		books.end()
	);

	cout << "Book deleted successfully.\n";

}