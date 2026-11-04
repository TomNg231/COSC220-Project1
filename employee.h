// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: employee.h
// Updated: 10/27/2026

#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <iostream>
#include <string>

using namespace std;

class Employee {
	private:
		string firstName, lastName;
		string SSN,BOD;
		float salary;
	public:
		
		Employee();
		Employee(string fn, string ln, string ssn,string bod, float s);
		string getFirstName();
		string getLastName();
		string getSSN();
		string getBOD();
		float getSalary();
		bool setFirstName(string fn);
		bool setLastName(string ln);
		bool setSSN(string ssn);
		bool setBOD(string bod);
		bool setSalary(float sal);
		friend ostream& operator<<(ostream& os, const Employee& employee);
		bool operator<(const Employee& RHS) const;
		bool operator==(const Employee& RHS) const;
};






#endif 	
