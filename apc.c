/*
Name :P.V.PAVAN KUMAR
ID:25031_091
Starting date: 28-02-2026
Ending Date: 7-3-2026
Submission Date: 8-3-2026
Class ID: 25031C
Description:
Project Name: Arbitrary Precision Calculator
Developed a calculator to do arithmetic operations with very large integers by using doubly linked lists.
Added functionality for addition, subtraction, multiplication, and division with proper handling of carry and borrow.
Handled negative numbers, leading zeros, and division by zero.
*/


#include "apc.h"


//creating the list
void create_list(char *opr, node **head, node **tail){
    for (int i = 0; opr[i] != '\0'; i++){
        insert_last(head, tail, opr[i] - '0');
    }
}

//validation part
int cla_validation(int argc, char *argv[]){
    if (argc != 4){
        printf("Invalid arguments. Use: ./a.out <operand1> <operator> <operand2>\n");
        return FAILURE;
    }
    int i = 0;
    //Operand1 validation 
    if (argv[1][0] == '+' || argv[1][0] == '-')
        i = 1;
    for (; argv[1][i]; i++){
        if (argv[1][i] < '0' || argv[1][i] > '9'){
            printf("Invalid in operand1, it should contain only digits\n");
            return FAILURE;
        }
    }
    i = 0;
    /* Operand2 validation */
    if (argv[3][0] == '+' || argv[3][0] == '-')
        i = 1;

    for (; argv[3][i]; i++){
        if (argv[3][i] < '0' || argv[3][i] > '9'){
            printf("Invalid in operand2, it should contain only digits\n");
            return FAILURE;
        }
    }
    return SUCCESS;
}

//insert last function
int insert_last(node **head, node **tail, int data){
    node *new = malloc(sizeof(node));
    if (new==NULL) return FAILURE;
    new->data = data;
    new->prev = new->next = NULL;
    if (*head == NULL){
        *head = *tail = new;
        return SUCCESS;
    }
    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;
    return SUCCESS;
}


//insert first function
int insert_first(node **head, node **tail, int data){
    node *new = malloc(sizeof(node));
    if (new==NULL) return FAILURE;
    new->data = data;
    new->prev = NULL;
    new->next = *head;
    if (*head){
        (*head)->prev = new;
	}
    else{
        *tail = new;
	}
    *head = new;
    return SUCCESS;
}


//printing the list members
void print_list(node *head){
    if (head==NULL){
        // printf("0\n");
        return;
    }

    while (head){
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}


//delete function used in subtraction and division
int delete_list(node **head, node **tail){
    node *temp;
    while (*head){
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
    return SUCCESS;
}


//removing all the zeros
void remove_pre_zeros(node **head){
    while (*head && (*head)->data == 0 && (*head)->next){
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}


//written extra function to check the size of the list because it works in subtraction and divison operation 
int list_len(node *head){
    int len = 0;
	node *temp=head;
    while (temp!=NULL){
        len++;
        temp = temp->next;
    }
    return len;
}


//comparing the list used in subtraction, division and multiplication
int compare_list(node *head1, node *head2){
    int len1 = list_len(head1);
    int len2 = list_len(head2);
    if (len1 > len2){ 
		return OPERAND1;
	}
    if (len2 > len1){
		return OPERAND2;
	}
    while (head1 && head2){
        if (head1->data > head2->data){
            return OPERAND1;
		}
        if (head2->data > head1->data){
            return OPERAND2;
		}
        head1 = head1->next;
        head2 = head2->next;
    }
    return SAME;
}