#include <stdio.h>
#include <string.h>

int isbnBook(int isbns[], int bookCount, int isbn);

void addBook(int isbns[], char name[][50],float price[],int quantityArray[], int *bookCount){
    if(*bookCount>=100){
        printf("Inventory is full!\n");
        return;
    }

    int isbn;
    printf("Enter book's ISBN no. :");
    scanf("%d",&isbn);

    if (isbnBook(isbns, *bookCount,isbn)!=-1){
        printf("ISBN already exist\n");
        return;
    }

    isbns[*bookCount]=isbn;

    printf("Enter name:");
    getchar();
    fgets(name[*bookCount], 50, stdin);name[*bookCount][strcspn(name[*bookCount], "\n")] = 0;

    printf("Enter price :");
    scanf("%f",&price[*bookCount]);

    printf("Enter quantity :");
    scanf("%d",&quantityArray[*bookCount]);

    (*bookCount)++;
    printf("Book added!\n");

}

int isbnBook(int isbns[], int bookCount, int isbn){
    for (int i = 0; i < bookCount; i++)
    {
        if (isbns[i]==isbn){
            return i;
        }
    }
    return -1;
}

void processBook(int isbns[], char name[][50],float price[],int quantityArray[], int bookCount){

    int isbn, quantity;

    printf("Enter book's ISBN no. :");
    scanf("%d",&isbn);
    int index = isbnBook(isbns, bookCount, isbn);
    if(index==-1) {
        printf("Book not found!\n");
        return;
    }
    printf("Enter quantity to sale :");
    scanf("%d",&quantity);

    if(quantityArray[index]<quantity) {
        printf("Insufficient stock!\n");
        return;
    }

    quantityArray[index]-=quantity;

    float total = price[index]*quantity;
    printf("Sale Successfully! \nTotal Amount: Rs%.2f\nRemaining Stocks are :%d",total,quantityArray[index]);
}

void LowStock(int isbns[], char titles[][50], float prices[], int quantityArray[], int bookCount) {
    printf("\n------Low Stock Report------\n");
    printf("ISBN\tTitle\t\t\tPrice\tQuantity\n");
    printf("------------------------------------------------\n");
    
    int found = 0;
    for(int i = 0; i < bookCount; i++) {
        if(quantityArray[i] < 5) {
            printf("%d\t%-20s\tRs%.2f\t%d\n", isbns[i], titles[i], prices[i], quantityArray[i]);
            found = 1;
        }
    }
    
    if(!found) {
        printf("No book with low stock!\n\n\n");
    }
}


int main() {

    int choise;

    int isbn[100], quantity[100],bookCount=0;
    char name[100][50];
    float price[100];

yokso:
    printf("\n-----Liberty Books System--------\n");
    printf("1. Add an new book \n2.Process a sale \n3.Generate low stock report\n ");
    scanf("%d",&choise);
    switch (choise)
    {
    case 1:
        addBook(isbn,name,price,quantity,&bookCount);
        goto yokso;
        break;
    case 2:
        processBook(isbn,name,price,quantity,bookCount);
        goto yokso;
        break;
    case 3:
        LowStock(isbn,name,price,quantity,bookCount);
        goto yokso;
        break;
    case 4:
        printf("Exiting....");
        return -1;
        break;
    
    default:
        printf("Invalid no!");
        goto yokso;
        break;
    }

    return 0;
}