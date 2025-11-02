#include <stdio.h>

int row, column;

int powerGrid[3][3]={0}; //3x3

int power =0, overload=1, maintenance=2;

void updateSector(int row, int column, int bitChoice, int valueChoice, int powerGrid[3][3]){

    switch (valueChoice)
    {
    case 0:
        powerGrid[row][column] &= ~(1 << bitChoice);
        break;
    case 1:
        powerGrid[row][column] |= (1 << bitChoice);
        break;
    default:
        printf("Invalid Choice!");
        break;
    }
}

void query(int row, int column ,int powerGrid[3][3]){
    int status = powerGrid[row][column];

    printf("\n------ Sector [%d][%d] Status ------\n", row, column);
    printf("Power: %s\n", (status & (1 << power)) ? "On" : "Off");
    printf("Overload: %s\n", (status & (1 << overload)) ? "Overload" : "Normal");
    printf("Maintenance: %s\n", (status & (1 << maintenance)) ? "Required" : "Not Required");   
}


void diagnostic(int powerGrid[3][3]) {
    int overloadDiog = 0, maintenanceDiog = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (powerGrid[i][j] & (1 << 1))
                overloadDiog ++;
            if (powerGrid[i][j] & (1 << 2))
                maintenanceDiog ++;
        }
    }

    printf("\n------- System Diagnostic ------\n");
    printf("Overloaded sectors: %d \n", overloadDiog);
    printf("Maintenance required : %d \n", maintenanceDiog);
    printf("-------------------------------------\n");
}


int main() {
    
    int choice;
    int bitChoice;
    int valueChoice;
    do
    {
        printf("\n1. Update sector status\n2. Find Query\n3. Run system diagnosis\n4. Exit\nEnter Choice: ");
        scanf("%d",&choice);

        switch (choice)
        {
        case 1:
            printf("\n\n-------------Update sector------------\n");
            printf("Enter coordinates for row and column :");
            scanf("%d %d",&row,&column);

            if (row < 0 || row >= 3 || column < 0 || column >= 3) {
                printf("Invalid coordinates!\n");
                break;
            }

            printf("0. Power status (on/off)\n1. Overload Warning\n2.Maintinance Required\nEnter choice :");
            scanf("%d",&bitChoice);

            printf("Enter value (1. Set / 0. Clear) :");
            scanf("%d",&valueChoice);

            updateSector(row, column,bitChoice,valueChoice,powerGrid);

            break;
        case 2:
            printf("\n-------------Query---------------\n");
            printf("Enter Coordinates for inquiry :");
            scanf("%d %d",&row,&column);

            if (row < 0 || row >= 3 || column < 0 || column >= 3) {
                printf("Invalid coordinates!\n");
                break;
            }

            query(row,column,powerGrid);

            break;
        case 3:
            diagnostic(powerGrid);
            break;
        case 4:
            printf("Exit!");
            return -1;
            break;
        
        default:
            printf("Invalid Choice");
            break;
        }

    } while (choice!=4);
    
    

    return 0;
}