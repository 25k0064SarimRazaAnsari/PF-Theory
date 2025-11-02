#include <stdio.h>
#include<string.h>
int main(){
    int amount, noOfTransition;
    char country[25];

    printf("Enter the amount of transaction =");
    scanf("%d",&amount);

    printf("Enter you country =");
    scanf("%s",&country);

    printf("Enter number of transition =");
    scanf("%d",&noOfTransition);

    if(amount>5000){
        printf("'Suspicious', your daily limit exceeds");
    }
    else if (strcmp(country, "Pakistan")!=0 && strcmp(country, "UAE")!=0){   // only allowed for Pakistan and UAE, other would me suspicious
        printf("'Suspicious', Foreign country transition");
    }
    
    else if (noOfTransition>3){
        printf("'Suspicious', too many transition");
    }
    
    else{
        printf("Transion is successfull");
    }
    return 0;
}