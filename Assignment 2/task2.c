#include <stdio.h>
#include<string.h>
//-1 Not True
char userName[50];
int cnic;

int qunatityToAdd;
int index=0;

struct product {
    int code;
    char name[50];
    int quantity;
    float price;
};

struct product inventory[4] ={
    {1, "Product 1", 50, 100.0},
    {2, "Product 2", 10, 200.0},
    {3, "Product 3", 20, 300.0},
    {4, "Product 4", 8, 150.0}
};

struct cartItem{
    int code;
    char name[50];
    int quantity;
    float price;
};

struct cartItem cart[4];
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
    printf("Code \t Name \t      Quantity \t Price\n");

    for (int i = 0; i < 4; i++)
    {
        printf("%d \t %s \t %d \t %.2f\n",inventory[i].code,inventory[i].name,inventory[i].quantity,inventory[i].price);
    }
    
}

//find product code

int findProductCode(int productCode){
    for (int i = 0; i < 4; i++){
        if (inventory[i].code==productCode){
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

   //To cont from here // check code of product and quantity then sub it.... 
    index=findProductCode(checkCode);

    if (index ==-1){
        printf("Product not found");
        return;
    }
    
        printf("Enter Quantity to add :");
        scanf("%d",&qunatityToAdd);
        
        if (inventory[index].quantity<qunatityToAdd){
            printf("Sorry no more quantity\n");
            printf("Only %d elements are left",inventory[index].quantity);
            return;
        }
        
            inventory[index].quantity-=qunatityToAdd;
            
            cart[cartCount].code = inventory[index].code;
            strcpy(cart[cartCount].name,inventory[index].name);
            cart[cartCount].quantity=qunatityToAdd;
            cart[cartCount].price=inventory[index].price;

            cartCount++;
        
    
}

void totalBill(){

    if (cartCount==0){
        printf("Cart is empty"); 
        return;
    }

    //print
    printf(" Name \t        Quantity \t\t Total\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < cartCount; i++){
        float tootal=cart[i].price*cart[i].quantity; //total in this bill

        printf("%s \t %d x Rs.%.2f =        %.2f\n",cart[i].name,cart[i].quantity,cart[i].price,tootal);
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

    if (strlen(userName)==0){
        printf("\nEnter username please!\n");
        return;
    }
    

    printf("User name   : %s\n",userName);
    printf("CNIC        : %d\n\n",cnic);

    printf(" Name \t        Quantity \t\t Total\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < cartCount; i++){
        float tootal=cart[i].price*cart[i].quantity; //total in this bill

        printf("%s \t %d x Rs.%.2f =        %.2f\n",cart[i].name,cart[i].quantity,cart[i].price,tootal);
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