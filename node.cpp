// Name: Tom Nguyen
// Class: COSC 220, Project 1
// File: node.cpp
// Updated: 10/27/2026

#include "employee.h"
#include "node.h"
#include <cstddef>

Node::Node()
{
	next =NULL;
}
Node::Node(Employee this_info, Node* nextNode)
{
	info = this_info;
	next = nextNode;	
}


