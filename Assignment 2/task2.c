#include <stdio.h>
#include<string.h>
//-1 Not True
char userName[50];
int cnic;

int qunatityToAdd;
int index=0;

//changing 

int itemCode[4]={1,2,3,4};
int itemQuantity[4]={50,10,20,8};
float itemPrice[4]={100.0,200.0,300.0,150.0};

int cartCode[4];
int cartQuantity[4];
float cartPrice[4];

//inside Function
int cartCount=0;

float total=0.0;
float totalDisc=0.0;

int promoFlag=0;



void customerInfo(){
    printf("Enter username :");
    getchar();
    fgets(userName,50,stdin);
    userName[strcspn(userName,"\n")]='\0';

    printf("Enter CNIC no :");
    scanf("%d",&cnic);

    printf("Customer Data Saved!");
}

void displayInventory(){
    printf("-----------Inventory----------\n");
    printf("Code \tQuantity \t Price\n");

    for (int i = 0; i < 4; i++)
    {
        printf("%d \t %d \t         %.2f\n",itemCode[i],itemQuantity[i],itemPrice[i]);
    }
    
}

//find product code

int findProductCode(int productCode){
    for (int i = 0; i < 4; i++){
        if (itemCode[i]==productCode){
            return i;
        }
    }
    return -1;
}

//index=found array no

void addItem(){
    int checkCode;
    
    float price;
    printf("Enter product no. :");
    scanf("%d",&checkCode);

    index=findProductCode(checkCode);

    if (index ==-1){
        printf("Product not found");
        return;
    }
    
        printf("Enter Quantity to add :");
        scanf("%d",&qunatityToAdd);
        
        if (itemQuantity[index]<qunatityToAdd){
            printf("Sorry no more quantity\n");
            printf("Only %d elements are left",itemQuantity[index]);
            return;
        }
        
            itemQuantity[index]-=qunatityToAdd;
            
            cartCode[cartCount] = itemCode[index];
            cartQuantity[cartCount]=qunatityToAdd;
            cartPrice[cartCount]=itemPrice[index];

            cartCount++;
        
    
}

void totalBill(){
    total=0;
    if (cartCount==0){
        printf("Cart is empty"); 
        return;
    }

    //print
    printf(" Quantity \t Price         \tTotal\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < cartCount; i++){
        float tootal=cartPrice[i]*cartQuantity[i]; //total in this bill

        printf("%d \t \tRs.%.2f =        %.2f\n",cartQuantity[i],cartPrice[i],tootal);
        total+=tootal;
    }

    char promoChoice, promo[25];

    printf("\nDo you have promo (y/n) :");
    scanf(" %c",&promoChoice);

    if (promoChoice=='Y'||promoChoice=='y'){
        printf("Enter promo code :");
        getchar();
        fgets(promo,25,stdin);
        promo[strcspn(promo,"\n")]='\0';

        promoFlag=strcmp(promo,"Eid2025");
        if(promoFlag==0){
            totalDisc=total*0.25;
            printf("\nBill before Discount      = Rs %.2f\n",total);
            printf("Discount                    = Rs -%.2f\n",totalDisc);
            printf("Bill After Discount         = Rs %.2f\n",total-totalDisc);
            promoFlag=1;
        }
        else {
            printf("\nWrong Promo!\n");
            printf("\nThe total bill is = %.2f",total);
        }
    }
    else{
        printf("\nThe total bill is = %.2f",total);
    }
    return;

}

void invoice(){
    total=0;
    if (strlen(userName)==0){
        printf("\nEnter username please!\n");
        return;
    }
    

    printf("User name   : %s\n",userName);
    printf("CNIC        : %d\n\n",cnic);

    printf(" Quantity \t Price         \tTotal\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < cartCount; i++){
        float tootal=cartPrice[i]*cartQuantity[i]; //total in this bill

        printf("%d \t \tRs.%.2f =        %.2f\n",cartQuantity[i],cartPrice[i],tootal);
        total+=tootal;
    }

    if(promoFlag){
            totalDisc=total*0.25;
            printf("\nBill before Discount      = Rs %.2f\n",total);
            printf("Discount                    = Rs -%.2f\n",totalDisc);
            printf("Bill After Discount         = Rs %.2f\n",total-totalDisc);
    }
    
    else {
            totalDisc=total*0;
            printf("\nBill before Discount      = Rs %.2f\n",total);
            printf("Discount                    = Rs -%.2f\n",totalDisc);
            printf("Bill After Discount         = Rs %.2f\n",total-totalDisc);
    }
    printf("-------------------------------------------\n");
   
}

int main() {

    int choice;
    yokso:
    printf("\n\n1. Customer info\n2.Display Inventory\n3.Add item to Cart\n4.Total Bill\n5.Invoice\n6.Exit\n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        customerInfo();
        goto yokso;
        break;
    case 2:
        displayInventory();
        goto yokso;
        break;
    case 3:
        addItem();
        goto yokso;
        break;
    case 4:
        printf("\n-------Cart Item---------\n\n");
        totalBill();
        goto yokso;
        break;
    case 5:
        printf("\n-------Invoice---------\n\n");
        
        invoice();
        goto yokso;
        break;
    case 6:
        printf("SAYONARA !");
        return -1;
        break;
    
    default:
        printf("Invalid Choice!");
        goto yokso;
        break;
    }

    return 0;
}