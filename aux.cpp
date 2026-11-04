// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: aux.cpp
// Updated: 10/27/2026

#include "aux.h"
#include "node.h"
#include "employee.h"
#include <string>
#include <cstddef>
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

Node* readDatabase (ifstream* databaseFile)
{
	string fn, ln, ssn,bod;
	float salary = .0;
	Node* employeeList = NULL;
	while ((*databaseFile) >> fn >> ln >> ssn >> bod >> salary)
	{ 
		Employee employees (fn, ln, ssn, bod, salary);
		insertEmployee(employeeList, employees);
	}
	return employeeList;
}

void writeDatabase (ofstream* databaseFile, Node* employeeList)
{
	Node* curr = employeeList;
	while (curr != NULL)
	{
		(*databaseFile) << curr->info << endl;
		curr = curr -> next;
	}
}

Node* insertEmployee (Node* &employeeList, Employee newEmployee)
{
	//3 case:
	//1.Empty list or the new node goes before the current head
	Node* temp = new Node (newEmployee);
		if(employeeList == NULL || newEmployee < employeeList->info)
		{
			temp->next=employeeList; //when the list is empty, the temp -> NULL
			employeeList=temp;
			return temp;
		}
	//2.Reject the duplicate SSN
	Node* scan = employeeList;
       	while (scan!=NULL)
	{	
		if (scan->info == newEmployee)
		{
			cout << "This SSN " << newEmployee.getSSN() << " already exists.\n";
			delete temp;
			return NULL;
		}
		scan = scan -> next;
	}
	//3.Insert into the non-first postion
	Node* prev = NULL;
	Node* curr = employeeList;
	while (curr!=NULL && curr->info < newEmployee)
	{
		prev = curr;
		curr = curr -> next;
	}
	prev -> next = temp;
	temp -> next = curr;
	return temp;
}

Node* modifyEmployee (Node* employeeList, string ssn, Employee newEmployee)
{
	//check with the given ssn
	////walk through -> print out the info of that employee'ssn
	//not found -> return NULL
	//found -> change the employee info and return the list
	Node* temp = employeeList;
	while (temp!=NULL)
	{
		if(temp->info.getSSN()==ssn)
		{
			temp->info=newEmployee;
			return temp;
		}
		temp = temp->next;
	}
	return NULL;	
}

bool deleteEmployee(Node* &employeeList, string ssn)
{
	//point to the first node
	//find the value of the node to be deleted
	//empty list, return false
	if(employeeList == NULL)
		return false;
	//delete the first employee in the list
	if(employeeList->info.getSSN() == ssn)
	{
		Node* temp = employeeList;
		employeeList = employeeList->next; 
		delete temp;
		return true;
	}
	//check the whole list to delete the ssn we want
	Node* curr = employeeList;
	Node* prev = NULL;
	while (curr!=NULL && curr->info.getSSN() != ssn) //stop at when found the target or end
	{
		prev = curr; //assign the address of curr to prev
		curr = curr->next; //move to the next address
	}
	if(curr==NULL) return false; //can not find the target
	prev->next=curr->next; //assign the next address that curr hold to prev
	delete curr; //then delete this curr 
	return true;
}
void retrieveEmployee(Node* employeeList, string searchCriteria, string searchStr, float searchVal)
{
	//searchStr: Firstname? Lastname? SSN?
	//searchVal: Salary
	//searchCriteria: pick which field to compare
	//task: fin
	// the match and print
	//traversal loop to check the match
	Node *curr = employeeList;
	int matchCount = 0;
	while (curr!=NULL)
	{
		bool match = false;
		if (searchCriteria == "firstname")
			match = (curr->info.getFirstName() == searchStr);
		else if(searchCriteria=="lastname")
			match = (curr->info.getLastName()==searchStr);
		else if(searchCriteria=="SSN")
			match = (curr->info.getSSN()==searchStr);
		else if(searchCriteria == "salary")
			match = (curr->info.getSalary()==searchVal); //Exactly value or >=?

		if(match)
		{
			if (matchCount ==0) printHeader();
			matchCount++;
			printEmployee(curr->info); //if match print that employee info out
		}
		curr=curr->next;
	}
	if(matchCount==0) cout << "No matching information\n";
}
void printDatabase(Node* employeeList)
{
       	printHeader();
     	Node* curr = employeeList;
   	while (curr != NULL)
 	{
		printEmployee(curr->info);
		curr = curr->next;
	}
}
void printEmployee (Employee e)
{
	cout << left << setw(12) << e.getFirstName() << setw(12) << e.getLastName()
               << setw(13) << e.getSSN() << setw(12) << e.getBOD()
               << fixed << setprecision(2) << e.getSalary() << endl;
}
void printHeader()
{
	cout << "\nEmployee Information\n";
       	cout << left << setw(12) << "First Name" << setw(12) << "Last Name"
         	<< setw(13) << "SSN" << setw(12) << "BOD" << "SALARY" << endl;
}
Node* findEmployee(Node* employeeList, string ssn)
{
	Node* curr = employeeList;
	while(curr != NULL && curr->info.getSSN() != ssn)
	{
		curr = curr -> next;
	}
	return curr;
}
bool confirm(string question)
{
	string ans;
	do
	{
		cout << question<<" (Y/N): ";
		cin >> ans;
	}while (ans != "Y" && ans != "y" && ans != "N" && ans != "n");	
	return ans == "Y" || ans == "y";
}
void deleteList(Node* &employeeList)
{
	while(employeeList!=NULL)
	{
		Node* temp = employeeList;
		employeeList = employeeList ->next;
		delete temp;
	}
}
Employee infoValidation(string fixedSSN)
{
	cout << "Enter employee's information\n";
	string fn, ln, ssn, bod;
	float sal = 0;
	Employee e;

	cout << "First name: ";
	cin >> fn;
	while (!e.setFirstName(fn))
	{
		cout << "Invalid: first name must be 1-9 characters. First name: ";
		cin >> fn;
	}

	cout << "Last name: ";
	cin >> ln;
	while (!e.setLastName(ln))
	{
		cout << "Invalid: last name must be 1-9 characters. Last name: ";
		cin >> ln;
	}

	if (fixedSSN != "")
		e.setSSN(fixedSSN); //modify: SSN cannot be changed
	else
	{
		cout << "SSN (###-##-####): ";
		cin >> ssn;
		while (!e.setSSN(ssn))
		{
			cout << "Invalid: SSN must be ###-##-####. SSN: ";
			cin >> ssn;
		}
	}

	cout << "Birthdate (MM-DD-YYYY): ";
	cin >> bod;
	while (!e.setBOD(bod))
	{
		cout << "Invalid: use MM-DD-YYYY (month 01-12, day 01-31). Birthdate: ";
		cin >> bod;
	}

	cout << "Salary: ";
	while (!(cin >> sal) || !e.setSalary(sal))
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid: salary must be a positive number. Salary: ";
	}
	return e;
}
