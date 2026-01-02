#include <stdio.h>
#include<stdlib.h>
#include <string.h>
#include "header.h"

int  sign1= 0 ;
extern opr OPR;

void check_operator(char *opr1, char *opr2);
int subtraction(dlist **head1, dlist **tail1, dlist **head2, dlist **tail2)
{
    int d_sub = 0;
    int borrow = 0;
     int digit1 = 0 ;
     int digit2 = 0 ;
    dlist *temp1, *temp2;
    temp1 = *tail1;
    temp2 = *tail2;
    if (sign1 == 1) // if opr1 > opr2
    {
        temp1 = *tail2;
        temp2 = *tail1;
    }
    while (temp1 != NULL || temp2 != NULL)
    { 
        digit1 = 0 ;
        digit2 = 0;
        if (temp1 != NULL && temp2 != NULL)
        {
            digit1 = temp1->data ;
            temp1 = temp1->prev ;

            digit2 = temp2->data ;
            temp2 = temp2->prev ;

        }
        else
            {
                digit1 = temp1->data ;
                temp1 = temp1->prev ;
               
            
        }
       
        digit1 -= borrow ;

            if(digit1 < digit2)
            {
                digit1 +=10;
                borrow = 1 ;
            }
            else
            {
                borrow = 0 ;
            }
            d_sub = digit1 - digit2 ;
            insert_at_first(&(OPR.headR), &(OPR.tailR), d_sub);
           
        }
        // to remove leading zeros ;
        while(OPR.headR && OPR.headR->data == 0 && OPR.headR->next !=NULL)
        {
            dlist *temp = OPR.headR ;
            OPR.headR = OPR.headR->next ;
            free(temp) ;
            OPR.headR->prev = NULL ;
        }
    }

void check_operator(char *opr1, char *opr2)
{
    int len1 = strlen(opr1);
    int len2 = strlen(opr2);
    int i = 0;
    if (len1 == len2)
    {
        while (opr1[i] != '\0')
        {
            if (opr1[i] < opr2[i]) // to check  operand1 is less than operand2
            {
                sign1 = 1; // flag for negative number
                break;
            }
            i++;
        }
    }
    else if (len1 < len2)
        sign1 = 1;
        else
        sign1 = 0 ;
}
