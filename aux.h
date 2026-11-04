// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: aux.h
// Updated: 10/27/2026

#ifndef AUX_H
#define AUX_H

#include "node.h"
#include <string>
#include <cstddef>
#include <fstream>

using namespace std;
//This aux.h is for auxiliary functions - prototype
Node* readDatabase (ifstream* databaseFile);
void writeDatabase(ofstream* databaseFile, Node* Employeelist);
Node* insertEmployee(Node* &employeeList, Employee newEmployee);
Node* modifyEmployee(Node* front,string ssn,Employee newEmployee);
bool deleteEmployee(Node* &employeeList,string ssn);
void retrieveEmployee(Node* employeeList, string searchCriteria, string searchStr, float searchVal=0.0);
void printDatabase(Node* employeeList);
void printEmployee(Employee e);
void printHeader();
Node* findEmployee(Node* employeeList, string ssn);
bool confirm(string question);
void deleteList(Node* &employeeList);
Employee infoValidation(string fixedSSN ="");
#endif
