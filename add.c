#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int sum = 0, carry = 0;  // initialize sum and carry
    node *temp1 = tail1;  // pointer to traverse first number from end
    node *temp2 = tail2;   // pointer to traverse second number from end

    // loop until both lists are done and no carry left
    while (temp1 != NULL || temp2 != NULL || carry)
    {
        sum = carry;  // start sum with carry value

        // add digit from first number if available
        if (temp1 != NULL)
        {
            sum = sum + temp1->data;  // add current digit
            temp1 = temp1->prev;      // move to previous digit
        }

        // add digit from second number if available
        if (temp2 != NULL)
        {
            sum = sum + temp2->data;  // add current digit
            temp2 = temp2->prev;      // move to previous digit
        }

        int res = sum % 10;   // get last digit of sum
        carry = sum / 10;     // update carry

        insert_first(headR, tailR, res);  // insert result digit at beginning
    }
}

