#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR){
    int borrow_flag = 0;    //initialize to zero 
    int sub = 0;    
    node *temp1 = tail1;    //copying the first tail poi ter to temp1
    node *temp2 = tail2;    //copying the second tail pointer to temp2
    while (temp1 != NULL || temp2 != NULL){
        int digit1 = 0;     //first we need to set as zero so that after next iteration it will again become zero
        int digit2 = 0;     //same as first second also the same
        if (temp1 != NULL){
            digit1 = temp1->data;
        }
        if (temp2 != NULL){
            digit2 = temp2->data;
        }
        //Apllying previous borrow
        if(borrow_flag){
        digit1 = digit1 - borrow_flag;
        borrow_flag=0;
        }
        if (digit1 < digit2){
            digit1 = digit1 + 10;
            borrow_flag = 1;
        }
        //make borro_flag as zero
        else{
            borrow_flag = 0;
        }
        sub = digit1 - digit2;
        insert_first(headR, tailR, sub);
        // Move to previous node 
        if (temp1 != NULL){
            temp1 = temp1->prev;
        }
        if (temp2 != NULL){
            temp2 = temp2->prev;
        }
    }
    // Remove leading zeros 
    remove_pre_zeros(headR);
}