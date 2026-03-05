/*
Name: Mona Ramirez
Date: 02/26/26
Purpose: program calculates employees annual pay based off the amount of money per pay period and amount of pay periods per year
*/

#include <iostream>

using namespace std;


int main()
{

    float payAmount{2200.0f},               // amount of pay, number of pay periods, total annual pay
          payPeriods{26},
          annualPay{0};

    annualPay = payAmount * payPeriods;     // calculation of annual pay

    cout << "Amount per Pay Period: $ " << payAmount << '\n' << "Number of Pay Periods Annually: " << payPeriods << '\n'
    << "Total Annual Pay: $ " << annualPay << '\n';

    return 0;

}