#include <stdio.h>
double calculateRepayment(double loan, double interestRate, double installment, int years, int currentYear) {

    if (years == 0 || loan <= 0) {
        return 0;
    }

    loan = loan + loan * interestRate;
    loan = loan - installment;
    if (loan < 0) {
        loan = 0;
    }

    printf("Year %d: Remaining loan is %.2f\n", currentYear, loan);
    return installment + calculateRepayment(loan, interestRate, installment, years - 1, currentYear + 1);
}

int main() {
    double loan = 200000;
    double interestRate = 0.03;
    double installment = 25000;
    int years = 3;

    printf("Schedule:\n");

    double totalPaid = calculateRepayment(loan, interestRate, installment, years, 1);

    printf("\nTotal Amount Paid Over %d Years is %.2f\n", years, totalPaid);

    return 0;
}