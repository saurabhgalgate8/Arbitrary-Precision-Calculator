/***************************************************************
 *                    PROJECT DOCUMENTATION
 *               ARITHMETIC PRECISION CALCULATOR (APC)
 *   Using 2D Linked List, Command Line Input and Modulus (%)
 *
 * -------------------------------------------------------------
 * 1. INTRODUCTION
 * -------------------------------------------------------------
 * APC performs arithmetic operations on very large integers which
 * cannot be stored in normal C data types. Digits are stored in a
 * custom 2D Linked List structure, enabling unlimited precision.
 *
 * Supported operations:
 *      - Addition
 *      - Subtraction
 *      - Multiplication
 *      - Division
 *      - Modulus (Remainder)
 *
 * Input Format:
 *      ./apc <operand1> <operator> <operand2>
 *
 * -------------------------------------------------------------
 * 2. DATA STRUCTURE : 2D LINKED LIST
 * -------------------------------------------------------------
 * Each digit is stored in:
 *
 *      struct Node {
 *          int data;          // one digit (0–9)
 *          struct Node *next; // next digit in row
 *          struct Node *down; // next row (multiplication rows, etc.)
 *      };
 *
 * Benefits:
 *      - Arbitrary number size
 *      - Easy digit-level operations
 *      - Efficient carry/borrow handling
 *      - Ideal for long division and modulus
 *
 * -------------------------------------------------------------
 * 3. COMMAND LINE INPUT
 * -------------------------------------------------------------
 * argv[1] → first operand
 * argv[2] → operator (+, -, x, /, %)
 * argv[3] → second operand
 *
 * Valid examples:
 *      ./apc 999999999 % 123
 *      ./apc 987654321 / 12345
 *      ./apc 123456 + 654321
 *
 * -------------------------------------------------------------
 * 4. DIVISION & MODULUS LOGIC (LONG DIVISION METHOD)
 * -------------------------------------------------------------
 * Division and Modulus both use the same long-division algorithm.
 *
 * dividend = OPR.head1
 * divisor  = OPR.head2
 *
 * STEP 1: Check divide-by-zero
 *      If divisor is zero → return FAILURE
 *
 * STEP 2: Build partial dividend (tempH)
 *      Read digits of dividend one-by-one.
 *
 * STEP 3: Compare partial dividend with divisor
 *      while (tempH >= divisor):
 *            subtract divisor from tempH
 *            increment div (quotient digit)
 *
 * STEP 4: Quotient digit is appended into quotient list
 *
 * STEP 5: After all digits processed:
 *      - Quotient  → OPR.headR (final result of '/')
 *      - Remainder → tempH     (final result of '%')
 *
 * SUMMARY:
 *      a / b → quotient
 *      a % b → remainder
 *
 * Modulus is simply the remainder linked list after division.
 *
 *
 * -------------------------------------------------------------
 * 5. MODULUS (%) OPERATION DETAILS
 * -------------------------------------------------------------
 * Modulus does NOT require a separate algorithm.
 * It directly reuses the division logic.
 *
 * How modulus works:
 *      1. Perform long division using linked lists.
 *      2. Ignore the quotient.
 *      3. The final tempH (partial dividend left)
 *         is the remainder.
 *
 * Therefore:
 *      a % b  = remainder obtained after long division
 *
 * Example:
 *      98765 % 123
 *
 * During division:
 *      Quotient  = 802
 *      Remainder =  89  ← (This is the modulus result)
 *
 * Implementation Steps:
 *      - Call division() internally
 *      - After division completes:
 *            remainder = tempH
 *      - Print the remainder linked list as the result of '%'.
 *
 * -------------------------------------------------------------
 * 6. COMPARE FUNCTION
 * -------------------------------------------------------------
 * compare(a, b):
 *      - Removes leading zeros from a
 *      - Compares digit count
 *      - If equal length → compares digit-by-digit
 *
 * Returns:
 *      SUCCESS → a >= b
 *      FAILURE → a < b
 *
 * Used in:
 *      - Division
 *      - Modulus
 *      - Subtraction validation
 *
 * -------------------------------------------------------------
 * 7. FEATURES
 * -------------------------------------------------------------
 * - Unlimited precision using 2D linked list
 * - Command line user interface
 * - Handles very large numbers
 * - Manual arithmetic logic (add, sub, mul, div, mod)
 * - Proper quotient–remainder separation for division/modulus
 *
 * -------------------------------------------------------------
 * 8. APPLICATIONS
 * -------------------------------------------------------------
 * - Cryptography (RSA, Big Integers)
 * - Banking and finance
 * - Arbitrary precision mathematics
 * - Scientific computations
 *
 * -------------------------------------------------------------
 * 9. CONCLUSION
 * -------------------------------------------------------------
 * The APC project implements full big-integer arithmetic using a 
 * custom 2D linked list. Long division is used to compute both 
 * quotient and remainder, enabling correct implementation of the 
 * modulus (%) operator.
 *
 * This project demonstrates:
 *      - Linked list manipulation
 *      - Command-line processing
 *      - Manual arithmetic algorithm design
 *      - Efficient handling of large integer values
 *
 ***************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "header.h"

int sign = 0;                                   // flag variable used to decide sign of the result if sign==0 result is +ve else negative
dlist *quotient = NULL;
opr OPR = {NULL, NULL, NULL, NULL, NULL, NULL};

int main(int argc, char *argv[])
{
    int flag = 1;
    if (argc < 4)
    {
        printf("Error : Input parameters are not sufficient\n");
        return 0;
    }
    char operation = validate_inputs(argv);
    // printf("sign :%d\n" ,sign);
    // printf("operation :%c\n",operation);
    if (operation != FAILURE)
    {
        // printf("%s ",argv[1]);        // to print operands and operator
        // printf("%s ",argv[2]);
        // printf("%s ",argv[3]);
        // printf(" = ");
        printf("\n\n");
        printf("╔══════════════════════════════════════╗\n");
        printf("║           ARBITRARY PRECISION        ║\n");
        printf("║              CALCULATOR              ║\n");
        printf("╚══════════════════════════════════════╝\n");

        printf("  Expression :  %s %c %s\n", argv[1], argv[2][0], argv[3]);
        printf("────────────────────────────────────────\n");
        printf("  Result     :  ");

    }
    else
        return 0;

    if(argv[1][0]=='+' || argv[1][0]=='-' )
    argv[1]++;
    if(argv[3][0]=='+' || argv[3][0]=='-' )
    argv[3]++;
  
   
    add_d_list(argv[1], argv[3]);                   // two add operands into list
    remove_leading_zeros(&OPR.head1,&OPR.head2) ;

    switch (operation)
    {
    case '+':
        addition(&(OPR.head1), &(OPR.tail1), &(OPR.head2), &(OPR.tail2));
        if(sign==1 && OPR.headR->data != 0)
        printf("-");
        print_result(OPR.headR);
        printf("\n");
        break;

    case '-':
        check_operator(argv[1], argv[3]);
        subtraction(&(OPR.head1), &(OPR.tail1), &(OPR.head2), &(OPR.tail2));
        if(sign==1 && OPR.headR->data != 0)
        printf("-");
        print_result(OPR.headR);
        // printf("\n");
        break;

    case '*':
    case 'x':
    case 'X':
    {
        multiplication(&(OPR.tail1), &(OPR.tail2));
        if(sign==1 && OPR.headR->data != 0)
        printf("-");
        print_result(OPR.headR);
        // printf("\n");
        break;
    }
    case '/':
    {
        if(division()==FAILURE)
        {
            printf("\nError : Division by zero is not allowed.\n");
            return 0 ;
        }
        if(sign==1 && OPR.headR->data != 0)
        printf("-");
        print_result(OPR.headR);
        // printf("\n");
        break;
    }
    case '%':
    {
        division();
        printf(" = ");
        if(sign==1)
        printf("-");
        print_result(quotient);
        // printf("\n");
    }
    default:
        flag = 0 ;
        printf("Error : Input Parameters are not valid !\n");
    }
    if(flag)
    {
        printf("\n────────────────────────────────────────\n");
        printf("            © 2025  SAURABH \n\n");
    }
}

int validate_inputs(char *argv[])
{
    int i = 1;

    /* ------------ Validate Operand1 -------------- */
    while (argv[1][i] != '\0')
    {
        if (!isdigit(argv[1][i]))
        {
            printf("Error : Operand1 is not valid input\n");
            return FAILURE;
        }
        i++;
    }

    /* ------------ Validate Operand2 -------------- */
    i = 1;
    while (argv[3][i] != '\0')
    {
        if (!isdigit(argv[3][i]))
        {
            printf("Error : Operand2 is not valid input  %c\n",argv[3][i]);
            return FAILURE;
        }
        i++;
    }

    /* ------------ Validate Operator -------------- */
    if (strlen(argv[2]) != 1)
    {
        printf("Error : Invalid operator \n");
        printf("Use only: +  -  *  /  %%\n");
        return FAILURE;
    }

    char opr = argv[2][0];

    if (opr != '+' && opr != '-' && opr != '*' && opr != 'x' &&
        opr != 'X' && opr != '/' && opr != '%')
    {
        printf("Error : Invalid operator\n");
        printf("Use only: +  -  *  /  %%\n");
        return FAILURE;
    }

        /* ------------ Determine Operand Signs ------------ */

    
    int flag1 = 0 ,flag2 = 0;

    /* ---------------------- to check the signs--------------------------------*/
    if (argv[1][0] != '+' && argv[1][0] != '-' )   // validating sign of 1st oprend
       {
           if (!isdigit(argv[1][0]))
           {
               printf("Error : Operand1 is invalid\n");
               return FAILURE;
           }
           else
           flag1 = 1 ;
           
       }
   

    if (argv[3][0] != '+' && argv[3][0] != '-' )
    {
        if (!isdigit(argv[3][0]))
        {
            printf("Error : Operand2 is invalid\n");
            return FAILURE;
        }
        else
        flag2 = 1 ;
    }
  
     
    /* if operand don't have any sign */
    if(flag1 && flag2)
    return opr ;

    int sign1 = (argv[1][0] == '-') ? -1 : +1;
    int sign2 = (argv[3][0] == '-') ? -1 : +1;

    // printf("sign1 :%d\n",sign1);
    // printf("sign2 :%d\n",sign2);
    
    /* ------------ Final Sign for *, /, % ------------- */

    if (opr == '*' || opr=='x' || opr== 'X' || opr == '/' || opr == '%')
    {
       sign = (sign1 * sign2 == +1) ?0 : 1;  // updating sign flag
       return opr;
    }

    /* ------------ Final Sign for + ------------------- */

    if (opr == '+')
    {
        if (sign1 == sign2)
            {
               
                sign  =  (sign1 == +1) ? 0: 1;  ;
               return '+' ;
           }


        // different sign → depends on magnitude
        char *num1 = (argv[1][0] == '+' || argv[1][0] == '-') ? argv[1] + 1 : argv[1];
        char *num2 = (argv[3][0] == '+' || argv[3][0] == '-') ? argv[3] + 1 : argv[3];
            printf("hii\n");
        if (strlen(num1) > strlen(num2))
            {
                sign = (sign1 == -1) ? 1 : 0 ;
                
            
            }
        if (strlen(num1) < strlen(num2))
           {
                sign =  (sign2 == +1) ?  0: 1;
       
           }

        if (strcmp(num1, num2) >= 0)
            {
                sign = (sign1 == +1) ? 0 : 1;
                
            }
        else   
        {
            sign = (sign2 == +1) ? 0 : 1;
           
        }
        return '-' ;
    }

    /* ------------ Final Sign for - ------------------- */

    if (opr == '-')
    {
        

        if (sign1 == sign2)
            {
                sign = (sign1 == +1) ? 0 : 1;
                return '-';
            }

        char *num1 = (argv[1][0] == '-' || argv[1][0] == '+') ? argv[1] + 1 : argv[1];
        char *num2 = (argv[3][0] == '-' || argv[3][0] == '+') ? argv[3] + 1 : argv[3];

        if (strlen(num1) > strlen(num2))
        {
            sign = (sign1 == +1) ? 0: 1;
        }
           
            
        if (strlen(num1) < strlen(num2))
           {
                sign = (sign2 == +1) ? 0: 1;
           }
               

        if (strcmp(num1, num2) >= 0)
            {
                 sign = (sign1 == +1) ? 0 : 1;
                
            }
        else
            {
                 sign = (sign1 == +1) ? 0 : 1;
            }
            return '+' ;
    }

    return FAILURE;
}

int remove_leading_zeros(dlist **head1 , dlist **head2)
 {

   dlist *temp = *head1;

    while (temp && temp->data == 0 && temp->next != NULL) // to remove leading zero
    {
        temp = temp->next;
        temp->prev = NULL;
    }

    *head1 = temp; //  update real pointer
    temp = *head2;

    while (temp && temp->data == 0 && temp->next != NULL) // to remove leading zero
    {
        temp = temp->next;
        temp->prev = NULL;
    }

    *head2 = temp; //  update real pointer
    return SUCCESS ;
}
int add_d_list(char *opr1, char *opr2)
{
    OPR.head1 = OPR.tail1 = OPR.head2 = OPR.tail2 = OPR.headR = OPR.tailR = NULL;
    int len = strlen(opr1) - 1;
    int temp = 0;
    while (len > -1)
    {
        temp = opr1[len] - 48;
        if (insert_at_first(&(OPR.head1), &(OPR.tail1), temp) == FAILURE)
        {
            printf("Error : Unable to add perform addition operation \n");
            return 0;
        }
        else
            len--;
    }
    // print_result(OPR.head1 , ' ');

    len = strlen(opr2) - 1;
    temp = 0;
    while (len > -1)
    {
        temp = opr2[len] - 48;
        if (insert_at_first(&(OPR.head2), &(OPR.tail2), temp) == FAILURE)
        {
            printf("Error : Unable to add perform addition operation \n");
            return 0;
        }
        else
            len--;
    }
    // print_result(OPR.head2, ' ');
    return SUCCESS;
}
int insert_at_first(dlist **head, dlist **tail, int data)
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
        (*head)->prev = new;
        new->next = *head;
        *head = new;
        return SUCCESS;
    }
}

int print_result(dlist *head)
{
    // printf("Answer :\n");
    if (head == NULL)
    {
        return FAILURE;
    }

    // if (sign == 1) // if opr1 > opr2 (sub)
    //     printf("-");

    // to remove leading zeros ;
    while (head && head->data == 0 && head->next != NULL)
    {
        dlist *temp = head;
        head = head->next;
        free(temp);
        head->prev = NULL;
    }
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    // printf("sign_last :%d\n",sign);
    return SUCCESS ;
}

int Free(dlist **head, dlist **tail)
{
    if (*head == NULL)
        return FAILURE;
    else
    {
        dlist *temp = *head;
        while (temp != NULL)
        {
            dlist *next = temp->next;
            free(temp);
            temp = next;
        }
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
}
