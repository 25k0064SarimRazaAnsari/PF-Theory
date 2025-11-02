#include<stdio.h>
int main(){
    int card1,card2,card3,card4,card5;
    printf("Enter your card (1-13) =");
    scanf("%d",&card1);
    printf("Enter your card (1-13) =");
    scanf("%d",&card2);
    printf("Enter your card (1-13) =");
    scanf("%d",&card3);
    printf("Enter your card (1-13) =");
    scanf("%d",&card4);
    printf("Enter your card (1-13) =");
    scanf("%d",&card5);

    if(card1>13 || card1<=0|| card2>13 || card2<=0 || card3>13 || card3<=0 || card4>13 || card4<=0|| card5>13 || card5<=0 ){
        printf("You entered wrong number, please retry");
        return 0;
    }

    if (card1==card2&&card2==card3&&card3==card4&&card4==card5)
    {
        printf("It is not a full house");
    }
    
    else if((card1==card2&&card2==card3&&card4==card5) || (card1==card2&&card2==card4&&card3==card5) || (card1==card2&&card2==card5&&card3==card4) 
    || (card3==card4&&card4==card5&&card1==card2) || (card5==card2&&card2==card4&&card1==card3) || (card3==card2&&card2==card5&&card1==card4) 
    || (card3==card2&&card2==card4&&card1==card5) || (card1==card5&&card5==card4&&card2==card3)|| (card1==card3&&card3==card5&&card2==card4) 
    || (card1==card3&&card3==card4&&card2==card5)){
        printf("Full house");
    }
    else{
        printf("It is not a full house");
    }
    return 0;
}