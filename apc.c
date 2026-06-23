#include "apc.h"

// Function definitions

// Insert node at beginning of list
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));  // allocate memory
    if(!new)
    {
        return FAILURE;   // return if allocation fails
    }

    new->data = data;     // assign data
    node *temp = *head;   // store current head

    if(*head == NULL)     // if list is empty
    {
        *head = *tail = new;
        new->prev = NULL;
        new->next = NULL;
    }
    else
    {
        *head = new;          // update head
        new->prev = NULL;
        new->next = temp;     // link to old head
        temp->prev = new;     // update previous link
    }

    return SUCCESS;
}

// Insert node at end of list
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));  // allocate memory
    if (!new)
    {
        return FAILURE;
    }

    new->data = data;   // assign data

    if (*head == NULL)  // if list empty
    {
        *head = new;
        *tail = new;
        new->prev = NULL;
        new->next = NULL;
    }
    else
    {
        new->next = NULL;      // last node next is NULL
        new->prev = *tail;     // connect with previous tail
        (*tail)->next = new;   // update old tail next
        *tail = new;           // update tail
    }

    return SUCCESS;
}

// Delete entire list
int delete_list(node **head, node **tail)
{
    node *temp = *head;   // start from head

    while (temp != NULL)
    {
        node *next = temp->next;  // store next node
        free(temp);               // free current node
        temp = next;              // move to next
    }

    *head = NULL;   // reset head
    *tail = NULL;   // reset tail

    return SUCCESS;
}

// Print the linked list
void print_list(node *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");   // if list empty
	}
	else
	{
	    printf("Head -> ");
	    while (head)		
	    {
		    printf("%d <-", head -> data);   // print data

		    head = head -> next;   // move forward

		    if (head)
		        printf("> ");
	    }
    	printf(" Tail\n");
    }
}

// Find length of list
int list_len(node *head)
{
    int count = 0;   // initialize counter

    while (head != NULL)
    {
        count++;            // increment count
        head = head->next;  // move forward
    }

    return count;   // return length
}

// Compare two numbers (lists)
int compare_list(node *head1, node *head2)
{
    // Skip leading zeros in both lists
    while (head1 && head1->data == 0) 
        head1 = head1->next;

    while (head2 && head2->data == 0) 
        head2 = head2->next;

    // If both empty → equal
    if (head1 == NULL && head2 == NULL)
        return SAME;

    // If first empty → second is greater
    if (head1 == NULL)
        return OPERAND2;

    // If second empty → first is greater
    if (head2 == NULL)
        return OPERAND1;

    int len1 = 0, len2 = 0;
    node *t1 = head1, *t2 = head2;

    // Count length of first list
    while (t1) 
    { 
        len1++; 
        t1 = t1->next; 
    }

    // Count length of second list
    while (t2) 
    { 
        len2++;
        t2 = t2->next; 
    }

    // Compare based on length
    if (len1 > len2) 
        return OPERAND1;

    if (len1 < len2) 
        return OPERAND2;

    // If same length, compare digit by digit
    while (head1 && head2)
    {
        if (head1->data > head2->data) 
            return OPERAND1;

        if (head1->data < head2->data) 
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }

    return SAME;   // both are equal
}

// Validate command line arguments
int cla_validation(int argc, char *argv[])
{
    if(argc != 4)
    {
        return 0;   // invalid argument count
    }

    // check valid operator
    if(!(argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == '*' || argv[2][0] == '/'))
    {
        return 0;
    }

    // check if first operand is digit
    for(int i = 0; argv[1][i] != '\0'; i++)
    {
        if(!isdigit(argv[1][i]))
        {
            return 0;
        }
    }

    // check if second operand is digit
    for(int i = 0; argv[3][i] != '\0'; i++)
    {
        if(!isdigit(argv[3][i]))
        {
            return 0;
        }
    }
}

// Create linked list from string number
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    while (opr[i] != '\0')
    {
        int digit = opr[i] - '0';   // convert char to int
        insert_last(head, tail, digit);  // insert at end
        i++;
    }
}

// Remove leading zeros from result
void remove_pre_zeros(node **head, node **tail)
{
    if (*head == NULL)
        return;

    node *temp;

    // remove zeros from beginning
    while (*head != NULL && (*head)->data == 0)
    {
        // if only one node (number = 0), keep it
        if (*head == *tail)
            return;

        temp = *head;
        *head = (*head)->next;   // move head forward
        (*head)->prev = NULL;    // update prev pointer
        free(temp);              // free old node
    }
}

