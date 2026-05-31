#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1,*temp2=tail2;
    node *headR2=NULL,*tailR2=NULL;//headR2 & tailR2 to keep intermediate multiplication result
    node *headAR=NULL,*tailAR=NULL;//headR2 & tailR2 to store intermediate multiplication result

    int count=0,carry=0,prod=0,k=0;
    temp1=tail1;temp2=tail2;//copying the tail1 and tail to temp1 and temp2 respectively
    while(temp2!=NULL){ //outer loop → iterate through each digit of operand2   
        carry=0,temp1=tail1;
            for(k=0;k<count;k++){
                insert_first(&headR2,&tailR2,0);
            }
            while(temp1!=NULL){
                prod=(temp1->data)*(temp2->data)+carry;
                carry=prod/10;
                insert_first(&headR2,&tailR2,(prod%10));
        temp1=temp1->prev;
    }
    //check for if it is their we need to add into it and pass for insert last function
    if(carry){
        insert_first(&headR2,&tailR2,carry);
    }
    //checking the count
    if(count==0){
        *headR=headR2;
        *tailR=tailR2;
    }
    //for addition property we need to add
    else{
        addition(*tailR,tailR2,&headAR,&tailAR);
        delete_list(headR,tailR);
        *headR=headAR;
        *tailR=tailAR;
    }
    headR2=tailR2=NULL;
    headAR=tailAR=NULL;
    temp2=temp2->prev;
    count++;
    }
    if(carry){      //final carry if anything present in it
        insert_first(&headR2,&tailR2,carry);
    }
}