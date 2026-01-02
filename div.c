#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "header.h"
extern int sign;
extern opr OPR;
extern dlist *quotient ;
int insert_at_last(dlist **head, dlist **tail, int data);

int compare(dlist **head1, dlist **head2);

int division()
{
    int div = 0;
    // int flag = 0 ;
    dlist *opr2H = OPR.head1;
    dlist *opr2T = OPR.tail1;
    dlist *headtR = NULL;         // temprorary result
    dlist *tailtR = NULL;
    dlist *tempH  =NULL ;
    dlist *tempT = NULL ;
   
 // devide by zero condition
 if(OPR.head2->data==0)
 return FAILURE ;


    while (opr2H !=NULL)      //
    {
        div = 0 ;
        insert_at_last(&tempH , &tempT , opr2H->data);
        opr2H = opr2H->next ;
        while(compare(&tempH, &OPR.head2) == SUCCESS){
            subtraction(&tempH ,&tempT ,&OPR.head2 , &OPR.tail2);
            Free(&tempH,&tempT);
            tempH = NULL ;
            tempT = NULL ;
            tempH = OPR.headR ;
            tempT = OPR.tailR ;
            OPR.headR = NULL ;
            OPR.tailR = NULL ;
            div++ ;
            // printf("inner while\n");
            // sleep(1);
            // flag = 1 ;
        }
        // if(flag)
        insert_at_last(&headtR , &tailtR , div) ;  // to insert div into temp Result
        // sleep(1);
    }

            OPR.headR = headtR ;
            OPR.tailR = tailtR ;
            quotient = tempH ;
}
       

int compare(dlist **head1, dlist **head2)
{
    int count1 = 0, count2 = 0;

    dlist *temp = *head1;

    while (temp && temp->data == 0 && temp->next != NULL) // to remove leading zero
    {
        // printf(" prec 0 :%d\n", temp->data);
        temp = temp->next;
        temp->prev = NULL;
    }

    *head1 = temp; //  update real pointer

    dlist *temp1 = temp, *temp2 = *head2;

    // printf("\nop1:");
    while (temp1 != NULL)
    {
        count1++;
        // printf("%d", temp1->data);
        temp1 = temp1->next;
    }
    // printf("\n");
    // printf("op2:");
    while (temp2 != NULL)
    {
        count2++;
        // printf("%d", temp2->data);
        temp2 = temp2->next;
    }

    // printf("\n");
    temp1 = *head1;
    temp2 = *head2;

    if (count1 == count2)
    {
        while (temp1 && temp2)
        {
            if (temp1->data < temp2->data)
            {
                // printf("digit length equall but first small  : %d , %d\n", temp1->data, temp2->data);
                // sign = 1;
                return FAILURE;
            }
            else if (temp1->data > temp2->data)
            {
                // sign = 0;
                return SUCCESS;
            }
            // else                   // WHEN BOTH ARE EQUAL
            // return SUCCESS ;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }
    }
    else if (count1 < count2)
       {
        //  sign = 1;
         return FAILURE;

       }
    else
       {
        //   sign = 0;
          return SUCCESS;
       } 
    return SUCCESS;
}

int insert_at_last(dlist **head, dlist **tail, int data)
{
    dlist *new = malloc(sizeof(dlist));
    if (new == NULL)
        return FAILURE;
    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    else
    {
        (*tail)->next = new;
        new->prev = *tail;
        *tail = new;
        return SUCCESS;
    }
}
