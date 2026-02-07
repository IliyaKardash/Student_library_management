#include <iostream>
#include <format>
#include <cctype>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "student.h"
#include "sqlite3.h"
#include "loan.h"

using std::cout;
using std::cin;
using std::format;


void Student::displayStudentData() const {
	std::cout << "ID: " << id << " | Name: " << name << " | Age: " << age << " | Grade: " << grade << "\n";
}

bool studentExists(const std::vector<Student>& students, int id) {
	for (const Student& s : students) {
		if (s.id == id)
			return true;
	}
	return false;
}


void loadStudents(sqlite3* db, std::vector<Student>& students) {
	students.clear();

	const char* sql = "SELECT id, name, age, grade FROM Students";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to load students\n";
		return;
	}

	while (sqlite3_step(stmt) == SQLITE_ROW) {
		int id = sqlite3_column_int(stmt, 0);
		std::string name = (const char*)sqlite3_column_text(stmt, 1);
		int age = sqlite3_column_int(stmt, 2);
		std::string grade = (const char*)sqlite3_column_text(stmt, 3);

		students.push_back(Student(id, name, age, grade));
	}
	sqlite3_finalize(stmt);
}

void addStudent(sqlite3* db, std::vector<Student>& students) {
	int id, age;
	std::string name, grade;

	cout << "ID of the student: ";
	cin >> id;
	cout << "Name of the student: ";
	cin >> name;
	cout << "Age of the student: ";
	cin >> age;
	cout << "Grade of the student: ";
	cin >> grade;

	const char* sql = "INSERT INTO Students (id,name,age,grade) VALUES (?, ?, ?, ?);";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare insert\n";
		return;
	}


	sqlite3_bind_int(stmt, 1, id);
	sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 3, age);
	sqlite3_bind_text(stmt, 4, grade.c_str(), -1, SQLITE_TRANSIENT);


	int rc = sqlite3_step(stmt);
	if (rc != SQLITE_DONE) {
		std::cout << "Insert failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(stmt);
		return;
	}



	sqlite3_finalize(stmt);

	students.push_back(Student(id, name, age, grade));
	cout << "Student was added successfully";
}

void listStudents(const std::vector<Student>& students) {
	for (const Student& student : students) {
		student.displayStudentData();
	}
}


void searchStudent(const std::vector<Student>& students) {
	bool found = false;
	int searchID;
	cout << "Write student's id you want to find: ";
	cin >> searchID;

	for (const Student& student : students) {
		if (student.id == searchID) {
			student.displayStudentData();
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "Student was not found\n";
	}
}


void deleteStudent(sqlite3* db, std::vector<Student>& students) {
	int studentID;
	cout << "Which ID you want to delete? :";
	cin >> studentID;

	// check if student has open loans

	if (!studentExists(students, studentID)) {
		cout << "Student with this ID doesn't exist";
		return;
	}

	if (studentHasActiveLoans(db, studentID)) {
		cout << "Cannot delete student with open loans.";
		return;
	}

	// Prepare deletion

	sqlite3_exec(db, "BEGIN;", nullptr, nullptr, nullptr);

	const char* sql = "DELETE FROM Students WHERE id = ?;";
	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
		std::cout << "Failed to prepare student deletion\n";
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	sqlite3_bind_int(stmt, 1, studentID);

	if (sqlite3_step(stmt) != SQLITE_DONE) {
		std::cout << "Student deletion failed: " << sqlite3_errmsg(db) << "\n";
		sqlite3_finalize(stmt);
		sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
		return;
	}

	int rowsDeleted = sqlite3_changes(db);

	if (rowsDeleted == 0) {
		cout << "No student was deleted.\n";
	}

	sqlite3_finalize(stmt);

	sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);

	students.erase(
		std::remove_if(
			students.begin(),
			students.end(),
			[studentID](const Student& s) {return s.id == studentID; }
		),
		students.end()
	);

	cout << "Student deleted successfully.";
}


void editStudent(std::vector<Student>& students) {
	int ID_to_edit;
	std::string newName;
	int newAge;
	std::string newGrade;

	cout << "Which ID you want to edit? :";
	cin >> ID_to_edit;

	for (Student& student : students) {
		if (student.id == ID_to_edit) {
			cout << "Enter new name: ";
			cin >> newName;
			student.name = newName;

			cout << "Enter new age: ";
			cin >> newAge;
			student.age = newAge;

			cout << "Enter new grade: ";
			cin >> newGrade;
			student.grade = newGrade;

			cout << format("Student ID {} was edited", ID_to_edit);
			return;
		}
	}

	cout << "Student was not found.";
}