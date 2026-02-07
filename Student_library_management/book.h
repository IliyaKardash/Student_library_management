#pragma once
#include <string>
#include <vector>
#include "sqlite3.h"


struct Book {
	int id;
	std::string title;
	std::string author;
	int year;
	bool available;

	Book(int id, std::string title, std::string author, int year, bool available)
		: id(id), title(title), author(author), year(year), available(available)
	{
	}

	void displayBookData() const;
};


void addBook(sqlite3* db,std::vector<Book>& books);
void listBooks(const std::vector<Book>& books);
void editBook(std::vector<Book>& books);
void loadBooks(sqlite3* db, std::vector<Book>& books);
void deleteBook(sqlite3* db, std::vector<Book>& books);
bool bookExists(const std::vector<Book>& books, int id);