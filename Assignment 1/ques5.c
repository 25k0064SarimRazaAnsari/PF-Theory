#include <stdio.h>
int main(){

    int no;
    int one=0,two=0,three=0,four=0,five=0,six=0,seven=0,eight=0,nine=0,zero=0;

    do
    {
        printf("Enter a no.");
       
        if(scanf("%d",&no)!=1){  // char not allowed
            break;
        }
        
        else if(no==0){
            zero++;
        }
        else if(no==1){
            one++;
        }
        else if(no==2){
            two++;
        }
        else if(no==3){
            three++;
        }
        else if(no==4){
            four++;
        }
        else if(no==5){
            five++;
        }
        else if(no==6){
            six++;
        }
        else if(no==7){
            seven++;
        }
        else if(no==8){
            eight++;
        }
        else if(no==9){
            nine++;
        }
        else {
            break;
        }
        
    } while (no<10 && no>=0);
    
    printf("---------------------------------------------------\n");
    printf("Number\t\t\t Number of occurance\n");
    printf("---------------------------------------------------\n");
    if(zero>0) {printf("0 \t\t|\t\t%d\n",zero);}
    if(one>0) {printf("1 \t\t|\t\t%d\n",one);}
    if(two>0) {printf("2 \t\t|\t\t%d\n",two);}
    if(three>0) {printf("3 \t\t|\t\t%d\n",three);}
    if(four>0) {printf("4 \t\t|\t\t%d\n",four);}
    if(five>0) {printf("5 \t\t|\t\t%d\n",five);}
    if(six>0) {printf("6 \t\t|\t\t%d\n",six);}
    if(seven>0) {printf("7 \t\t|\t\t%d\n",seven);}
    if(eight>0) {printf("8 \t\t|\t\t%d\n",eight);}
    if(nine>0) {printf("9 \t\t|\t\t%d\n",nine);}
    
    printf("---------------------------------------------------\n");
    return 0;

}