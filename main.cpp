// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: main.cpp
// Updated: 10/27/2026

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include "employee.h"
#include "node.h"
#include "aux.h"

using namespace std;
enum MenuChoice {INSERT = 'I', MODIFY = 'M', DELETE = 'D', RETRIEVE = 'R', PRINT = 'P', QUIT = 'Q' };
int main()
{
    cout << "\t\t***Welcome to the Employee Database Program***\n\n";
    char i = ' ';		
    Node* front = NULL;
               
    cout << "Reading the database.....\n";
    ifstream fin("employee.db");
    if (!fin.is_open())
    {
     	    cout << "Could not open employee.db\n";
	    return 1;
    }

    front = readDatabase(&fin); //build a linkled list from the database file
    fin.close();
    printDatabase(front);
    do
    {
        cout << "\nI to Insert Employee\n"
                "M to Modify Employee\n"
                "D to Delete Employee\n"
                "R to Retrieve Employee\n"
		"P to Print Database\n"
                "Q to Quit the program\n"
		"Enter command: ";
        string input;
	if (!(cin>> input)) input = "Q"; //difference input => automatically to Q
        i =(input.length() == 1) ? toupper(static_cast<unsigned char>(input[0])): ' ';// "abc"-> invalid

	switch (i)
	{
		case INSERT:
		{
			Employee e = infoValidation();
			insertEmployee(front, e);
			printDatabase(front);
			break;
		}
		case MODIFY:
        	{
			cout <<"Enter employee's SSN to modify: ";
			string ssn;
			cin >> ssn;
			Node* found = findEmployee(front, ssn); //check if SSN exists first
			if(found == NULL)
			{
				cout << "No information\n";
				break;
			}
			printHeader();
			printEmployee(found->info);//show the information before changing
			Employee e = infoValidation (ssn);
			if(confirm("Save these changes?"))
			{
				modifyEmployee(front, ssn, e);
				printDatabase(front);
			}else cout <<"Modify cancelled\n";
			break;
        	}	
		case DELETE:
		{
           		cout << "Enter employee's SSN to delete: ";
	   		string ssn;
	   		cin >> ssn;
	   		Node* found = findEmployee(front, ssn);
			if (found ==NULL)
			{
				cout << "No information\n";
				break;
			}
			printHeader();
			printEmployee(found->info);
			if(confirm("Delete this employee?"))
			{
				deleteEmployee(front, ssn);
				cout <<"Delete successfully\n";
			}
			else cout << "Delete cancelled\n";
			break;
        	}

		case RETRIEVE:
        	{	
	        	cout << "Enter following information to retrieve\n";
			cout << "Search Criteria (firstname/lastname/SSN/salary): ";
			string searchCriteria;
			cin >> searchCriteria;
			string searchStr;
			float searchVal=.0;
			if (searchCriteria == "firstname" || searchCriteria == "lastname" || searchCriteria == "SSN")
			{
				cout << "Search for: ";
				cin >> searchStr;
			}
			else if (searchCriteria == "salary")
			{
				cout << "Employee's Salary: ";
				while(!(cin >> searchVal))
				{
					cin.clear();
					cin.ignore(1000,'\n');
					cout << "Please enter a number: ";
				}
			}else
			{
				cout << "Invalid search criteria\n";
				break;
			}
			retrieveEmployee(front,searchCriteria,searchStr,searchVal);
			break;
        	}	
		case PRINT:
			printDatabase(front);
			break;
		case QUIT:
			break;
		default:
       	         	cout << "Invalid option, try again.\n";
	}
} while (i != QUIT);


    cout << "\nYou are exiting the program\n";
    cout <<"Now saving new data to employee.db\n";
    ofstream fout("employee.db");
    if(!fout.is_open()) cout<<"Could not open employee.db, data not saved\n";
	
    else
	
	{

		writeDatabase(&fout, front);
    		fout.close();
    		cout<<"Saved!\n";
	}
	deleteList(front);
    return 0;


}
