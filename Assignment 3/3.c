#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char role[50];
    float pay;
};

void showEmployees(struct Employee arr[], int count) {
    printf("\n--- Employee Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("Employee %d:\n", i + 1);
        printf(" Name        : %s\n", arr[i].name);
        printf(" ID          : %d\n", arr[i].id);
        printf(" Designation : %s\n", arr[i].role);
        printf(" Salary      : %.2f\n\n", arr[i].pay);
    }
}

void highestPaid(struct Employee arr[], int count) {
    int maxIndex = 0;

    for (int i = 0; i < count; i++) {
        if (arr[i].pay > arr[maxIndex].pay) {
            maxIndex = i;
        }
    }

    printf("Name        : %s\n", arr[maxIndex].name);
    printf("ID          : %d\n", arr[maxIndex].id);
    printf("Designation : %s\n", arr[maxIndex].role);
    printf("Salary      : %.2f\n", arr[maxIndex].pay);
}

void lookupEmployee(struct Employee arr[], int count) {
    int option;
    printf("\nSearch employee by:\n1. ID\n2. Name\n");
    scanf("%d", &option);

    if (option == 1) {
        int empID;
        printf("Enter ID: ");
        scanf("%d", &empID);

        for (int i = 0; i < count; i++) {
            if (arr[i].id == empID) {
                printf("\nEmployee Found:\n");
                printf(" Name        : %s\n", arr[i].name);
                printf(" ID          : %d\n", arr[i].id);
                printf(" Designation : %s\n", arr[i].role);
                printf(" Salary      : %.2f\n", arr[i].pay);
                return;
            }
        }
        printf("Employee not found.\n");
    }

    else if (option == 2) {
        char searchName[50];
        printf("Enter Name: ");
        scanf("%s", searchName);

        for (int i = 0; i < count; i++) {
            if (strcmp(arr[i].name, searchName) == 0) {
                printf(" Name        : %s\n", arr[i].name);
                printf(" ID          : %d\n", arr[i].id);
                printf(" Designation : %s\n", arr[i].role);
                printf(" Salary      : %.2f\n", arr[i].pay);
                return;
            }
        }
        printf("Employee not found.\n");
    }
}

void applyBonus(struct Employee arr[], int count, float limit) {
    printf("\n--- Applying Bonus to Employees Below Salary %.2f ---\n", limit);
    for (int i = 0; i < count; i++) {
        if (arr[i].pay < limit) {
            arr[i].pay *= 1.10;
            printf("Bonus added to: %s\n", arr[i].name);
        }
    }
}

int main() {
    int count;

    printf("Enter number of employees: ");
    scanf("%d", &count);

    struct Employee arr[count];

    for (int i = 0; i < count; i++) {
        printf("\nEnter details for Employee %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &arr[i].id);

        printf("Name: ");
        scanf("%s", arr[i].name);

        printf("Designation: ");
        scanf("%s", arr[i].role);

        printf("Salary: ");
        scanf("%f", &arr[i].pay);
    }

    showEmployees(arr, count);

    highestPaid(arr, count);

    lookupEmployee(arr, count);

    applyBonus(arr, count, 50000);

    showEmployees(arr, count);

    return 0;
}