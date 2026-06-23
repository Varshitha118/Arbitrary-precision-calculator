#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0;   // initialize borrow
    node *temp1 = tail1;  // pointer for first number
    node *temp2 = tail2;  // pointer for second number

    // loop both lists are traversed until NULL
    while (temp1 != NULL || temp2 != NULL)
    {
        int d1 = 0, d2 = 0;   // digits from both numbers

        // get digit from first number
        if (temp1 != NULL)
        {
            d1 = temp1->data;
            temp1 = temp1->prev;  // move to previous digit
        }

        // get digit from second number
        if (temp2 != NULL)
        {
            d2 = temp2->data;
            temp2 = temp2->prev;  // move to previous digit
        }

        int diff = d1 - d2 - borrow;  // subtract digits with borrow

        // if result is negative, take borrow
        if (diff < 0)
        {
            diff = diff + 10;  // adjust digit
            borrow = 1;        // set borrow for next step
        }
        else
        {
            borrow = 0;        // no borrow needed
        }

        insert_first(headR, tailR, diff);  // store result digit at front
    }
}

