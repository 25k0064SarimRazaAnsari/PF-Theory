#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int usedTime;
};

int main() {
    
    int maxBooks, operations;
    printf("Enter the books capacity and operations:\n");
    scanf("%d %d", &maxBooks, &operations);

    struct Book rack[100];
    int currentBooks = 0;
    int timeCounter = 0;

    while (operations--) {

        char op[15];
        printf("Enter the operation :\n");
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {

            int bookID, pop;
            printf("Enter x and y:\n");
            scanf("%d %d", &bookID, &pop);

            int index = -1;


            for (int i = 0; i < currentBooks; i++) {
                if (rack[i].id == bookID) {
                    index = i;
                    break;
                }
            }

            if (index != -1) {
                
                rack[index].popularity = pop;
                rack[index].usedTime = timeCounter++;
            } 
            else {
        
                if (currentBooks < maxBooks) {
                    rack[currentBooks].id = bookID;
                    rack[currentBooks].popularity = pop;
                    rack[currentBooks].usedTime = timeCounter++;
                    currentBooks++;
                }
                else {
             
                    int lruIndex = 0;

                    for (int j = 1; j < currentBooks; j++) {
                        if (rack[j].usedTime < rack[lruIndex].usedTime) {
                            lruIndex = j;
                        }
                    }

              
                    rack[lruIndex].id = bookID;
                    rack[lruIndex].popularity = pop;
                    rack[lruIndex].usedTime = timeCounter++;
                }
            }
        }
        else if (strcmp(op, "ACCESS") == 0) {

            int bookID;
            printf("Enter x please:\n");
            scanf("%d", &bookID);

            int foundIndex = -1;

            for (int i = 0; i < currentBooks; i++) {
                if (rack[i].id == bookID) {
                    foundIndex = i;
                    break;
                }
            }

            if (foundIndex != -1) {
                printf("%d\n", rack[foundIndex].popularity);
                rack[foundIndex].usedTime = timeCounter++;
            } 
            else {
                printf("-1\n");
            }
        }
    }

    return 0;
}