// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: node.h
// Updated: 10/27/2026

#ifndef NODE_H
#define NODE_H

#include "employee.h"
#include <cstddef>

using namespace std;

class Node
{
	public:
		Employee info;
		Node* next;
		Node();
		Node (Employee info, Node* nextNode=NULL);
};

#endif
