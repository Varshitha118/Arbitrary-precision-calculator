#include "apc.h"
#include <ctype.h>

int is_valid_number(char *str)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
        i++;

    if (str[i] == '\0')
        return 0;

    while (str[i])
    {
        if (!isdigit(str[i]))
            return 0;
        i++;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    /* Validate number of arguments */
    if (argc != 4)
    {
        printf("Use: %s <operand1> <operator> <operand2>\n", argv[0]);
        return FAILURE;
    }

    /* Validate operator */
    if (argv[2][1] != '\0' ||
        (argv[2][0] != '+' &&
         argv[2][0] != '-' &&
         argv[2][0] != 'x' &&
         argv[2][0] != 'X' &&
         argv[2][0] != '/'))
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    /* Validate operands */
    if (!is_valid_number(argv[1]) || !is_valid_number(argv[3]))
    {
        printf("Invalid operand\n");
        return FAILURE;
    }

    char oper = argv[2][0];
    char *num1 = argv[1];
    char *num2 = argv[3];

    int sign1 = 1, sign2 = 1;

    if (num1[0] == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if (num1[0] == '+')
    {
        num1++;
    }

    if (num2[0] == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if (num2[0] == '+')
    {
        num2++;
    }

    create_list(num1, &head1, &tail1);
    create_list(num2, &head2, &tail2);

    int final_sign = 1;

    switch (oper)
    {
        case '+':
        {
            if (sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                final_sign = sign1;
            }
            else
            {
                int ret = compare_list(head1, head2);

                if (ret == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    final_sign = sign1;
                }
                else if (ret == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    final_sign = sign2;
                }
                else
                {
                    insert_first(&headR, &tailR, 0);
                }
            }

            remove_pre_zeros(&headR, &tailR);

            if (final_sign == -1 && headR->data != 0)
                printf("-");

            print_list(headR);
            printf("\n");
            break;
        }

        case '-':
        {
            sign2 = -sign2;

            if (sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                final_sign = sign1;
            }
            else
            {
                int ret = compare_list(head1, head2);

                if (ret == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    final_sign = sign1;
                }
                else if (ret == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    final_sign = -sign1;
                }
                else
                {
                    insert_first(&headR, &tailR, 0);
                }
            }

            remove_pre_zeros(&headR, &tailR);

            if (final_sign == -1 && headR->data != 0)
                printf("-");

            print_list(headR);
            printf("\n");
            break;
        }

        case 'x':
        case 'X':
        {
            multiplication(tail1, tail2, &headR, &tailR);

            final_sign = sign1 * sign2;

            if (final_sign == -1 && headR->data != 0)
                printf("-");

            print_list(headR);
            printf("\n");
            break;
        }

        case '/':
        {
            node *headRem = NULL, *tailRem = NULL;

            if (head2 == NULL ||
                (head2->data == 0 && head2->next == NULL))
            {
                printf("Division by zero\n");
                return FAILURE;
            }

            int ret = compare_list(head1, head2);

            if (ret == OPERAND2)
            {
                insert_first(&headR, &tailR, 0);
                headRem = head1;
                tailRem = tail1;
            }
            else
            {
                division(head1, head2, tail2,
                         &headR, &tailR,
                         &headRem, &tailRem);
            }

            final_sign = sign1 * sign2;

            remove_pre_zeros(&headR, &tailR);
            remove_pre_zeros(&headRem, &tailRem);

            printf("Quotient: ");
            if (final_sign == -1 && headR->data != 0)
                printf("-");

            print_list(headR);

            printf("\nRemainder: ");
            print_list(headRem);
            printf("\n");
            break;
        }
    }

    return SUCCESS;
}