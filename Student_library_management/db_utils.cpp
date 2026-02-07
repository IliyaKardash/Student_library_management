#include <iostream>
#include "sqlite3.h"


void createTables(sqlite3* db) {
    const char* sql =
        "CREATE TABLE IF NOT EXISTS Students ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT, "
        "age INTEGER, "
        "grade TEXT);"

        "CREATE TABLE IF NOT EXISTS Books ("
        "id INTEGER PRIMARY KEY, "
        "title TEXT, "
        "author TEXT, "
        "year INTEGER, "
        "available INTEGER);"

        "CREATE TABLE IF NOT EXISTS Loans ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "student_id INTEGER, "
        "book_id INTEGER, "
        "date TEXT);";

    char* err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::cout << "SQL error: " << err << "\n";
        sqlite3_free(err);
    }
}
