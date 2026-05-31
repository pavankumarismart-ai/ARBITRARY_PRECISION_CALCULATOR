#include "apc.h"

/* Function to perform addition */
void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    //to store the sum and carry as zero to store in linked list form
    int sum = 0, carry = 0;
    while (temp1 != NULL || temp2 != NULL){
        int digit1 = 0, digit2 = 0;
        // Fetching digit from first list
        if (temp1 != NULL){
            digit1 = temp1->data;
            temp1 = temp1->prev;
        }
        // Fetching the digit from the second list 
        if (temp2 != NULL){
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }
        //adding all the sum and checking whether we need to add carry or not
        sum = digit1 + digit2 + carry;
        if (sum > 9){
            int remainder = sum % 10;
            insert_first(headR, tailR, remainder);
            carry = sum / 10;
        }
        //afterwards we need make carry as zero and we just need to pass the sum into insert last function
        else{
            insert_first(headR, tailR, sum);
            carry = 0;
        }
    }
    // Insert remaining carry which is added at the last
    if (carry){
        insert_first(headR, tailR, carry);
        carry = 0;
    }
}