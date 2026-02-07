#include <iostream>
#include <format>
#include <cctype>
#include "student.h"
#include "loan.h"
#include "book.h"
#include "sqlite3.h"
#include "db.h"

std::vector<Student> students;
std::vector<Book> books;

using std::cout;
using std::cin;
using std::format;



int main() {

    
    sqlite3* db;


    if (sqlite3_open("library.db", &db) != SQLITE_OK) {
        cout << "Failed to open database.";
        return 1;
    }
    createTables(db);
    loadStudents(db, students);
    loadBooks(db, books);
    loadLoans(db);

	bool running = true;

	while (running) {


        // Library management system
        
        std::cout << "\n===== Library Management System =====\n";
        cout << "1. Student Management System\n";
        cout << "2. Book Management System\n";
        cout << "3. Loan Management System\n";
        cout << "4. Quit\n";
        cout << "Choose an option: ";
        


        int choice;
        cin >> choice;

        // Student menu
        if (choice == 1) {
            
            std::cout << "\n===== Student Management System =====\n";
            std::cout << "1. Add student\n";
            std::cout << "2. List students\n";
            std::cout << "3. Search student\n";
            std::cout << "4. Edit student\n";
            std::cout << "5. Delete student\n";
            std::cout << "6. Exit\n";
            std::cout << "Choose an option: ";

            int student_choice;
            cin >> student_choice;

            switch (student_choice) {
            case 1:addStudent(db,students); break;
            case 2:listStudents(students); break;
            case 3:searchStudent(students); break;
            case 4:editStudent(students); break;
            case 5:deleteStudent(db,students); break;
            case 6:running = false; cout << "Bye!" << "\n"; break;
            default: cout << "Invalid choice. Try again.\n"; break;
            }

        }

        // Book menu


        else if (choice == 2) {

            std::cout << "\n===== Book Management System =====\n";
            std::cout << "1. Add a book\n";
            std::cout << "2. List books\n";
            std::cout << "3. Edit a book\n";
            std::cout << "4. Delete a book\n";
            std::cout << "5. Exit\n";
            std::cout << "Choose an option: ";

            int book_choice;
            cin >> book_choice;

            switch (book_choice) {
            case 1:addBook(db,books); break;
            case 2:listBooks(books); break;
            case 3:editBook(books); break;
            case 4:deleteBook(db, books); break;
            case 5:running = false; cout << "Bye!" << "\n"; break;
            default: cout << "Invalid choice. Try again.\n"; break;
            }

        }


        // Borrow menu

        else if (choice == 3) {

            std::cout << "\n===== Loan Management System =====\n";
            std::cout << "1. Borrow a book\n";
            std::cout << "2. Return a book \n";
            std::cout << "3. List loans\n";
            std::cout << "4. Exit\n";
            std::cout << "Choose an option: ";

            int loan_choice;
            cin >> loan_choice;

            switch (loan_choice) {
            case 1:borrowBook(db,books,students); break;
            case 2:returnBook(db,books); break;
            case 3:listLoans(students, books); break;
            case 4:running = false; cout << "Bye!" << "\n"; break;
            default: cout << "Invalid choice. Try again.\n"; break;
            }

        }

        else if (choice == 4) {
            running = false; cout << "Bye!\n"; break;
        }
        

	}

	return 0;
    sqlite3_close(db);
}