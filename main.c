

#include "apc.h"


int main(int argc, char *argv[]){
    //assigning all the pointers to NULL
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    //4 flags are initilaized to zero because to perform operations for addition like 
    //10 + 20 = 30--->normal addition without prior signs
    //-10 +20 = 10--->operation of subraction but based on the operand which is big
    //10 + -20 = -10--->operation of subtraction but based of operand which is big
    //-10 + -20 = -30--->operation is addition but we need to add minus symbol at the end  
    
    //It will acts same thing for subtraction flag
    int positive_flag1 = 1, positive_flag2 = 1;
    int negative_flag1 = 0, negative_flag2 = 0;

    //checking the arguement count 4 if it is less than or greater than 4 it will show error
    if (cla_validation(argc, argv) == FAILURE){
        return 0;
    }

    //Checking the sign of operand1
    if (argv[1][0] == '-'){
        negative_flag1 = 1;
        positive_flag1 = 0;
        argv[1]++;
    }

    else if (argv[1][0] == '+'){
        argv[1]++;
    }

    //Checking sign of operand2
    if (argv[3][0] == '-'){
        negative_flag2 = 1;
        positive_flag2 = 0;
        argv[3]++;
    }
    //checks whether first it have sign or not and checks mainly only for '+ sign
    else if (argv[3][0] == '+'){
        argv[3]++;
    }

    //creating list for both operand1 and operand2
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);
    char oper = argv[2][0];

    //for all basic 4 operations checking all type basic operations 
    switch (oper){  // if any other operation it will return invalid operator
    //Addition operation 
    case '+':{
        remove_pre_zeros(&head1);
        remove_pre_zeros(&head2);
        if ((positive_flag1 && positive_flag2) || (negative_flag1 && negative_flag2)){
            addition(tail1, tail2, &headR, &tailR);
            if (negative_flag1 && negative_flag2)
                printf("-");
        }
        else{
            int cmp = compare_list(head1, head2);
            if (cmp == OPERAND1){
                subtraction(tail1, tail2, &headR, &tailR);
                if (negative_flag1)
                    printf("-");
            }
            else{
                subtraction(tail2, tail1, &headR, &tailR);
                if (negative_flag2)
                    printf("-");
            }
        }
        break;
    }

    //Subtraction operation
    case '-':{
        remove_pre_zeros(&head1);
        remove_pre_zeros(&head2);
        // convert subtraction to addition by flipping operand2 sign 
        if (positive_flag2){
            positive_flag2 = 0;
            negative_flag2 = 1;
        }
        else{
            positive_flag2 = 1;
            negative_flag2 = 0;
        }
        if ((positive_flag1 && positive_flag2) || (negative_flag1 && negative_flag2)){
            addition(tail1, tail2, &headR, &tailR);
            if (negative_flag1 && negative_flag2)
                printf("-");
        }
        else{
            int cmp = compare_list(head1, head2);
            if (cmp == OPERAND1){
                subtraction(tail1, tail2, &headR, &tailR);
                if (negative_flag1)
                    printf("-");
            }
            else{
                subtraction(tail2, tail1, &headR, &tailR);
                if (negative_flag2)
                    printf("-");
            }
        }
        break;
    }

    //Multiplication operation
    //we are using fall through statements we can use 'x' and 'X' for multiplying
    case 'X':
    case 'x':{
        remove_pre_zeros(&head1);
        remove_pre_zeros(&head2);
        multiplication(tail1, tail2, &headR, &tailR);
        if ((negative_flag1 && positive_flag2) || (positive_flag1 && negative_flag2))
            printf("-");
        break;
    }

    //Divison operation
    case '/':{
        remove_pre_zeros(&head1);
        remove_pre_zeros(&head2);

        division(head1, head2, tail2, &headR, &tailR);

        if ((negative_flag1 && positive_flag2) || (positive_flag1 && negative_flag2))
            printf("-");

        break;
    }
    //for all default case for except '+','-','*','/'
    default:
        printf("Invalid operator\n");
        return 0;
    }
    //removing all pre-zeros
    remove_pre_zeros(&headR);
    print_list(headR);
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    return 0;
}