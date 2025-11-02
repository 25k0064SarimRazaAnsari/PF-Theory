#include <stdio.h>
#include <string.h>

int stack[10];
int i=0;

void push(){
    
    if (i==10)
    {
        printf("\nStack is overflowing!\n");
        return;
    }

    printf("\nEnter no to push = ");
    scanf("%d",&stack[i]);
    
    i++;

    return;
}

void pop(){
    if (i==0){
        printf("\nStack is underflowing\n");
        return;
    }
    i--;
    printf("\nElement is Poped: %d",stack[i]);
    
    
    
    return;

}

void peek(){
    if (i==0){
        printf("\nStack is empty!\n");
        return;
    }
    
    printf("\nPEEK\n");
    printf("Peek element is : %d\n",stack[i-1]);
}

void display(){
    if (i==0){
        printf("Stack is empty!\n");
        return;
    }
    
    printf("------Stack-----\n");
    for(int j = i-1; j >= 0; j--){
        printf("%9d\n",stack[j]);
    }
    
}



int main() {
    int choice;
    
    do
    {
        printf("\n\n1.Push\n2.Pop\n3.Peek\n4.Display\n5.Exit\n");
        printf("Enter Choice :");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            push();
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exit");
            return -1;
            break;
        
        default:
            printf("Wrong Choice");
            break;
        }
    } while (choice!=5);
    

    return 0;
}