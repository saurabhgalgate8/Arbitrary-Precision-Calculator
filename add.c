#include<stdio.h>
#include"header.h"
extern int sign ;
extern opr OPR ;

int addition(dlist **head1,dlist **tail1,dlist **head2, dlist **tail2)
{
    int d_sum = 0 ;
    int carry = 0;
    dlist *temp1=*tail1,*temp2=*tail2;

    // compare(head1,head2);
    while(temp1!=NULL ||temp2!=NULL)
    {
        if(temp1!=NULL && temp2!=NULL)
        {
            d_sum = temp1->data + temp2->data + carry ;
            carry = 0;
            if(d_sum >9 && (temp1->prev!=NULL ||  temp2->prev!=NULL) )     // for 1 st digits sum we need the result (no need of carry)
            {
                d_sum = d_sum % 10 ; // it gives second digit
                carry=1;
            }
            insert_at_first(&(OPR.headR), &(OPR.tailR),d_sum);
            temp1 = temp1->prev ;
            temp2 = temp2->prev ;
        }
        else if ((temp1!=NULL && temp2==NULL))
        {
            d_sum = temp1->data + 0 + carry ;
            carry = 0;
             if(d_sum >9 && temp1->prev!=NULL)  // if first digit then no need of carry
            {
                d_sum = d_sum % 10 ; // it gives second digit
                carry=1;
            }
            insert_at_first(&(OPR.headR), &(OPR.tailR),d_sum);
            temp1 = temp1->prev ;
            // temp2 = temp2->prev ;   
        }
        else 
        {
            d_sum =  0 +temp2->data + carry ;
            carry = 0;
            if(d_sum >9 && temp2->prev !=NULL)
            {
                d_sum = d_sum % 10 ; // it gives second digit
                carry=1;
            }
            insert_at_first(&(OPR.headR), &(OPR.tailR),d_sum);
            // temp1 = temp1->prev ;
            temp2 = temp2->prev;
        }
    }
    if(carry==1)
    insert_at_first(&(OPR.headR), &(OPR.tailR),1);

    // print_result(OPR.headR);
}
