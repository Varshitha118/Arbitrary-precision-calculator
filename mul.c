#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *headR1 = NULL ,*tailR1 = NULL; // final result list
    node *headR2 = NULL,*tailR2 = NULL;  // temporary result for each digit multiplication
    node *headAR = NULL, *tailAR = NULL; // result after addition

    node *temp2 = tail2;  // pointer for second number
    int count = 0;        // number of zeros to append

    // Traverse second number from last digit
    while(temp2 != NULL)
    {
        node *temp1 = tail1; // pointer for first number
        int carry = 0;       // initialize carry

        // Multiply one digit of temp2 with entire temp1
        while(temp1 != NULL)
        {
            int product = temp1->data * temp2->data + carry; // multiply + carry

            int digit = product % 10;  // get last digit
            carry = product / 10;      // update carry

            insert_first(&headR2, &tailR2, digit); // store result digit at first

            temp1 = temp1->prev; // move to previous digit
        }

        // If carry left, insert it
        if(carry > 0)
        {
            insert_first(&headR2, &tailR2, carry);  
        } 

        // Add zeros at end based on position
        for(int i = 0; i < count; i++)
        {
            insert_last(&headR2, &tailR2, 0);
        }

        // If first multiplication result, assign directly
        if(headR1 == NULL)
        {
            headR1 = headR2;
            tailR1 = tailR2;

            headR2 = NULL;  // reset temp list to avoid reuse
            tailR2 = NULL;
        }
        else
        {
            // Add previous result with current temp result
            addition(tailR1, tailR2, &headAR, &tailAR);   

            delete_list(&headR1, &tailR1); // delete old result
            delete_list(&headR2, &tailR2); // delete temp result

            headR1 = headAR;  // update result
            tailR1 = tailAR;

            headAR = tailAR = NULL; // reset for next iteration
        }

        temp2 = temp2->prev; // move to next digit in second number
        count++;             // increase zero count
    }

    // Assign final result
    *headR = headR1;
    *tailR = tailR1;  
}
