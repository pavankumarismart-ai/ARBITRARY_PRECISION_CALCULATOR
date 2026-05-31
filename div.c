#include "apc.h"

void division(node *headL1, node *head_opr2, node *tail_opr2,node **headR, node **tailR){
    //Function to perform division of two large numbers stored as DL
    node *head_opr1 = NULL;
    node *tail_opr1 = NULL;
    node *tempL1 = headL1;
    //temp pointer used to traverse the dividend list
    if (head_opr2->data == 0 && head_opr2->next == NULL){
        printf("Error: Any number Divide by zero is not defined\n");
        return;
    }
    // CASE 2 : Dividend = 0 
    if (headL1->data == 0 && headL1->next == NULL){
        insert_last(headR, tailR, 0);
        return;
    }
    while (tempL1 != NULL){
        insert_last(&head_opr1, &tail_opr1, tempL1->data);
        remove_pre_zeros(&head_opr1);   //Remove leading zeros from the partial dividend
        int sub_count = 0;      //stores how many times divisor fits so count is used
        while (compare_list(head_opr1, head_opr2) != OPERAND2){
            node *head_sr = NULL;
            node *tail_sr = NULL;
            subtraction(tail_opr1, tail_opr2, &head_sr, &tail_sr);  //Subtract divisor
            delete_list(&head_opr1, &tail_opr1);
            //Update partial dividend with subtraction
            head_opr1 = head_sr;
            tail_opr1 = tail_sr;
            sub_count++;
        }
        //keeping the quotient value digit
        insert_last(headR, tailR, sub_count);
        tempL1 = tempL1->next;
    }
}
