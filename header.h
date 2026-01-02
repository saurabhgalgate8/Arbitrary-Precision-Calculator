
#ifndef Header
#define Header

#define SUCCESS 1
#define FAILURE 0


typedef struct DLL
{
   int data ;
   struct DLL *prev ;
   struct DLL *next ;
}dlist;

typedef struct operations
{
     dlist *head1,*tail1 ,*head2,*tail2,*headR,*tailR;
}opr;


int validate_inputs(char *argv[]);
int remove_leading_zeros(dlist ** , dlist **);
int add_d_list(char *opr1 , char *opr2);
int addition(dlist **head1,dlist **tail1,dlist **head2, dlist **tail2);
int subtraction(dlist **head1,dlist **tail1,dlist **head2, dlist **tail2);
void check_operator(char *opr1,char *opr2);
int multiplication(dlist **tail1 , dlist **tail2);
int division();
int insert_at_first(dlist ** head , dlist **tail ,int data);
int print_result(dlist *head);
int Free(dlist **head ,dlist **tail);
int compare(dlist **head1 , dlist **head2);

#endif