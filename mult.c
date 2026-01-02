#include <stdio.h>
#include <stdlib.h>
#include "header.h"

extern int sign;
extern opr OPR;

int multiplication( dlist **tail1, dlist **tail2)
{
    OPR.headR = NULL;
    OPR.tailR = NULL;
    int res = 0;
    int carry = 0;

    dlist *temp1 = *tail1;
    dlist *temp2 = *tail2;

    dlist *headTR1 = NULL; // to store tempery results ;
    dlist *tailTR1 = NULL;
    dlist *headTR2 = NULL; // to store tempery results ;
    dlist *tailTR2 = NULL;
    //  insert_at_first(&(headTR1), &(tailTR1), 0);
    //  insert_at_first(&(headTR2), &(tailTR2), 0);  // initialy 0 : store
    int count = 0;

    if (temp1 == NULL || temp2 == NULL)
    {
        printf("Error: operand list not initialized\n");
        return FAILURE;
    }

    while (temp2 != NULL)
    {

        // to add zero for next
        for (int k = 0; k < count; k++)
        {
            insert_at_first(&(headTR2), &(tailTR2), 0);
        }
        while (temp1 != NULL)
        {

            res = ((temp1->data) * (temp2->data)) + carry;
            carry = 0;
            if (res > 9) // to check carry
            {
                carry = res / 10;
                res = res % 10;
            }
            if (count == 0)
                insert_at_first(&(headTR1), &(tailTR1), res);
            else
                insert_at_first(&(headTR2), &(tailTR2), res);

            temp1 = temp1->prev; // to move next digit of first oprand
        }
                                                              
        {
            if (count == 0)                                     // after complition of 1 operand mul with digit of second operand updating carry
                insert_at_first(&(headTR1), &(tailTR1), carry);
            else
                insert_at_first(&(headTR2), &(tailTR2), carry);

            carry = 0; // after adding update with 0
        }

        if (temp1 == NULL)
        {
            addition(&(headTR1), &(tailTR1), &(headTR2), &(tailTR2)); // to perform addition after compliation of

            Free(&headTR1,&tailTR1);        // to free the old data

            headTR1 = OPR.headR;
            tailTR1 = OPR.tailR;
            if (temp2->prev != NULL) // we have print result if there is no next digit so to avoid headR and tailR to point NULL
            {
                OPR.headR = NULL;
                OPR.tailR = NULL;
            }
            Free(&headTR2,&tailTR2);             // to free the old data
           
            // headTR2 = NULL;
            // tailTR2 = NULL;
            temp1 = OPR.tail1;
            temp2 = temp2->prev;
        }
        count++;
    }
    return SUCCESS;
}
