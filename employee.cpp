// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: employee.cpp
// Updated: 10/27/2026

#include "employee.h"
#include <string>
#include <cctype>
using namespace std;

Employee::Employee()
{
	firstName = "_ ";
	lastName = "_ ";
	SSN = "N/a";
	BOD = "N/a";
	salary = 0.0;
}
	
              
Employee::Employee(string fn, string ln, string ssn,string bod, float s)
{
	firstName = fn;
	lastName = ln;
	SSN = ssn;
	BOD = bod;
	salary = s;
}
               
string Employee::getFirstName()
{
	return firstName;
}
string Employee::getLastName()
{
	return lastName;
}

string Employee::getSSN()
{
	return SSN;
}
               
string Employee::getBOD()
{
	return BOD;
}

float Employee::getSalary()
{
	return salary;
}
//input validation: First Name and Last Name must under 10 characters              
bool Employee::setFirstName(string fn)
{
	if(fn.length()<1 || fn.length() > 9)
		return false;
	firstName = fn;
	return true;
}
                
bool Employee::setLastName(string ln)
{
	if(ln.length()<1 || ln.length() >9)
		return false;
	lastName = ln;
	return true;
}
//input validation: SSN
//format ###-##-####
bool Employee::setSSN (string ssn)
{
	if (ssn.length() != 11)
        return false;
    	for (int i = 0; i < 11; i++)
    	{
        	if (i == 3 || i == 6)
        	{
            		if (ssn[i] != '-')
                	return false;
        	}
        else if (!isdigit(static_cast<unsigned char>(ssn[i])))
		return false;
    	}
	SSN = ssn;
	return true;
}
//input validation: birth date
//format MM-DD-YYYY, month 1-12, day 1-31
bool Employee::setBOD(string bod)
{
	if (bod.length() != 10) return false;
	for (int i =0; i<10; i++)
	{
		if(i==2 || i==5)
		{
			if(bod[i]!='-') return false;
		}
		else if(!isdigit(static_cast<unsigned char>(bod[i]))) return false;
	}
	int m = stoi(bod.substr(0,2));
	int d = stoi(bod.substr(3,2));
	if(m<1||m>12||d<1||d>31) return false;
	BOD = bod;
	return true;
}

bool Employee::setSalary(float sal)
{
	if(sal<=0)
		return false;
	salary = sal;
	return true;
}

ostream& operator<<(ostream& os, const Employee& employee)
{
	os << employee.firstName << " " << employee.lastName << " ";
	os << employee.SSN << " ";
	os << employee.BOD<<" ";
	os << employee.salary;
	return os;
}

bool Employee::operator<(const Employee& RHS) const
{
	return SSN<RHS.SSN;
}
bool Employee::operator==(const Employee& RHS) const
{
	return SSN == RHS.SSN;
}
