#pragma once
#include <string>
#include <vector>
#include "sqlite3.h"

struct Student {
	int id;
	std::string name;
	int age;
	std::string grade;

	Student(int id, std::string name, int age, std::string grade)
		: id(id), name(name), age(age), grade(grade)
	{
	}

	void displayStudentData() const;

};


bool studentExists(const std::vector<Student>& students, int id);
void addStudent(sqlite3* db, std::vector<Student>& students);
void listStudents(const std::vector<Student>& students);
void searchStudent(const std::vector<Student>& students);
void editStudent(std::vector<Student>& students);
void deleteStudent(sqlite3* db, std::vector<Student>& students);
void loadStudents(sqlite3* db, std::vector<Student>& students);
