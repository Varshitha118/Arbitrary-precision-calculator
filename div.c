#include "apc.h"

void division(node *head_L1, node *head2, node *tail2, node **headR, node **tailR, node **headRem, node **tailRem)
{
    node *head1 = NULL, *tail1 = NULL;   // temporary list for dividend part
    node *L1_temp = head_L1;             // pointer to traverse original dividend
    node *head_SR = NULL, *tail_SR = NULL; // store subtraction result
    int subcount = 0;                   // count how many times subtraction happens

    // Traverse each digit of dividend
    while (L1_temp != NULL)
    {
        insert_last(&head1, &tail1, L1_temp->data); 

        remove_pre_zeros(&head1, &tail1);

        // Keep subtracting divisor until result < divisor
        while (compare_list(head1, head2) != OPERAND2)
        {
            subtraction(tail1, tail2, &head_SR, &tail_SR); // subtract divisor

            delete_list(&head1, &tail1);  // delete old dividend part

            head1 = head_SR;   // update with new result
            tail1 = tail_SR;

            head_SR = tail_SR = NULL;  // reset temp result list

            subcount++;  // increment quotient digit
        }

        insert_last(headR, tailR, subcount);  // store quotient digit

        subcount = 0;  // reset counter for next digit

        L1_temp = L1_temp->next;  // move to next digit
    }

    remove_pre_zeros(headR, tailR);  // remove leading zeros in result

    // If quotient is empty, set it as 0
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }

    // Assign remainder
    *headRem = head1;
    *tailRem = tail1;

    // If remainder is empty, set it as 0
    if (*headRem == NULL)
    {
        insert_last(headRem, tailRem, 0);
    }
}
