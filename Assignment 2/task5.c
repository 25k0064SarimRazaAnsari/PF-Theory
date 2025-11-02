#include <stdio.h>
#include <ctype.h>
#include <string.h>


void reversal(char arr[]){
    int length=strlen(arr);
    for (int i = 0; i < length/2; i++)
    {
        char temp =arr[i];
        arr[i]=arr[length-i-1];
        arr[length-i-1]=temp;
    }
}

char bitToggle(char arr){
    arr^=(1<<1);
    arr^=(1<<4);
    return arr;
}

void encode(char arr[]){
    reversal(arr);

    for (int i = 0;arr[i]!='\0'; i++)
    {
        arr[i]=bitToggle(arr[i]);
    }
    printf("Encoded message : %s\n",arr);
    
}

void decode(char arr[]){
    reversal(arr);

    for (int i = 0;arr[i]!='\0'; i++)
    {
        arr[i]=bitToggle(arr[i]);
    }
    printf("Decoded message :%s\n",arr);
}


int main() {
    char arr[100];
    int choise;
    yokso:
    printf("\n1. Encode message\n2. Decode message\n3. Exit\n");
    scanf("%d",&choise);
    getchar();
    switch (choise)
    {
    case 1:
        printf("------Encode message------\n");
        printf("Enter text message to encode :");
        fgets(arr, sizeof(arr), stdin);
        arr[strcspn(arr, "\n")] = 0;    
        encode(arr);
        goto yokso;
        break;
    case 2:
        printf("------Decode message------\n");
        printf("Enter text message to decode :");
        fgets(arr, sizeof(arr), stdin);
        arr[strcspn(arr, "\n")] = 0;    
        decode(arr);
        goto yokso;
        break;

    case 3:
        printf("Exiting...");
        return -1;
        break;
    default:
        printf("You entered wrong number\n");
        goto yokso;
        break;
    }
    
    return 0;
}