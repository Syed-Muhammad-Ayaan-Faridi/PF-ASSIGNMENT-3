#include <stdio.h>


void calculateRepayment(float loan, int percentage, int years);

int main()
{

    calculateRepayment(100000.0, 5, 3);
    return 0;
}

void calculateRepayment(float loan, int percentage, int years)
{
    float amountpaid;
    static int i = 1;
    // base case
    if (loan <= 0 || years == 0)
    {
        return;
    }
    loan = loan + (loan*((float)percentage/100));
    printf("%f\n",loan);
    amountpaid = loan/years;
    printf("%f\n",amountpaid);
    loan -= amountpaid;
    printf("Year %d: Remaining Loan: %f\n", i, loan);
    i++;
    calculateRepayment(loan,percentage,years-1);
}