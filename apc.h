#ifndef APC_H
#define APC_H

#include <stdio.h>  
#include <string.h>   
#include <stdlib.h>   
#include <ctype.h>

// Macros for status
#define SUCCESS		1   // operation successful
#define FAILURE		0   // operation failed

// Macros for comparison results
#define SAME		0   // both operands are equal
#define OPERAND1	1   // first operand is greater
#define OPERAND2	2   // second operand is greater

// Doubly linked list node structure
typedef struct node
{
    struct node *prev;   // pointer to previous node
    int data;            // store digit
    struct node *next;   // pointer to next node
}node;

// Arithmetic operation functions
void addition(node *tail1, node *tail2, node **headR, node **tailR);        // add two numbers
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);     // subtract two numbers
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);  // multiply two numbers
void division(node *head_L1, node *head2, node *tail2, node **headR, node **tailR, node **headRem, node **tailRem);// divide two numbers

// Input validation and list creation
int cla_validation(int argc, char *argv[]);      // validate command line arguments
void create_list(char *opr, node **head, node **tail); // create linked list

// Linked list operations
int insert_first(node **head, node **tail, int data); // insert node at beginning
int insert_last(node **head, node **tail, int data);  // insert node at end
int delete_list(node **head, node **tail);            // delete entire list
void print_list(node *head);                          // print list

// Utility functions
int compare_list(node *head1, node *head2);  // compare two numbers
int list_len(node *head);                    // find length of list
void remove_pre_zeros(node **head, node **tail); // remove leading zeros

#endif
