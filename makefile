# Name: Tom Nguyen
# Class: COSC 220, Project 1
# File: makefile
# Updated: 10/27/2026

EmployeeProg: main.o employee.o node.o aux.o
	g++ main.o employee.o node.o aux.o -o EmployeeProg

main.o: main.cpp employee.h node.h aux.h
	g++ -c main.cpp

employee.o: employee.cpp employee.h
	g++ -c employee.cpp

node.o: node.cpp node.h employee.h
	g++ -c node.cpp

aux.o: aux.cpp aux.h node.h employee.h
	g++ -c aux.cpp

clean:
	rm -rf main.o employee.o node.o aux.o EmployeeProg
