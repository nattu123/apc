#include <stdio.h>
#include <stdlib.h>
#include "apc.h"
void swap(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    //function to swap two lists
    Dlist *temp = NULL;
    temp = *head1;

    *head1 = *head2;
    *head2 = temp;
    temp = *tail1;
    *tail1 = *tail2;
    *tail2 = temp;
}


// int sub_ele(Dlist **head1, Dlist **head2, Dlist **head3, Dlist **tail1, Dlist **tail2, Dlist **tail3)
// {
//     int n = 0, b = 0;
//     Dlist *temp1 = *tail1, *temp2 = *tail2;
//     while (temp1 || temp2)
//     {
//         if (b == 1)
//         {
//             //borrow
//             if (temp1->data == 0)
//             {
//                 //data is 0
//                 n = 9 + temp1->data;
//                 b = 1;
//                 temp1->data = 9;
//             }
//             else
//             {
//                 //data is not 0
//                 n = temp1->data - 1;
//                 b = 0;
//             }
//         }
//         else
//         {
//             //no borrow
//             n = temp1->data;
//         }

//         if (temp2 != NULL && temp1 != NULL)
//         {
//             if (temp1->data < temp2->data)
//             {
//                 //borrow
//                 n = 10 + n;
//                 b = 1;
//             }
//             //subtraction of each digit
//             n = n - temp2->data;
//             //store the ans new node
//             if (dl_insert_first(head3, tail3, n) == SUCCESS)
//             {
//                 //traverse the lists
//                 temp1 = temp1->prev;
//                 temp2 = temp2->prev;
//             }
//             else
//             {
//                 //new node not created
//                 return FAILURE;
//             }
//         }
//         else if (temp1 != NULL)
//         {
//             //if list2 is empty
//             if(b == 1)
//             {
//                 //borrow
//                 n = n;
//             }
//             //store the ans new node
//             if (dl_insert_first(head3, tail3, n) == SUCCESS)
//             {
//                 temp1 = temp1->prev;
//                 // temp2 = temp2->prev;
//             }
//             else
//             {
//                 //new node not created
//                 return FAILURE;
//             }
//         }
//     }
//     return 0;
// }


int sub_ele(Dlist **head1, Dlist **head2, Dlist **headR, Dlist **tail1, Dlist **tail2, Dlist **tailR)
{
    // NULL check for the input lists
    if (!head1 || !(*head1) || !tail1 || !(*tail1)) return FAILURE;
    if (!head2 || !(*head2) || !tail2 || !(*tail2)) return FAILURE;

    int borrow = 0;
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    while (temp1) 
    {
        int num1 = (temp1) ? temp1->data : 0;
        int num2 = (temp2) ? temp2->data : 0; // If temp2 is NULL, use 0

        temp1 = temp1->prev;
        if (temp2) temp2 = temp2->prev;

        // Perform subtraction
        int sub = num1 - num2 - borrow;
        if (sub < 0) 
        {
            sub += 10;
            borrow = 1;
        } 
        else 
        {
            borrow = 0;
        }

        // Insert the result at the beginning
        if (dl_insert_first(headR, tailR, sub) == FAILURE) return FAILURE;
    }

    // Remove leading zeroes from the result
    // remove_leading_zeroes(headR, tailR);

    return SUCCESS;
}
