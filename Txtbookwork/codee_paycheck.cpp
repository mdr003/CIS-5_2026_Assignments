/*
File: codee_paycheck.cpp
Author: Mona Ramirez 
Date: 03/03/26
Purpose: calculate gross pay based off user input $/hr and number of hours
worked. With pay being doubled for hours greater than 40.
*/
#include <iostream>
#include <iomanip>

using namespace std;

int main()
{

const short OTLIMIT{40};

float hours{0},
      oTHour{0},
      DolPrHr{0},
      grssPay{0};

cout << "This program calculates the gross paycheck." << '\n' <<
"Input the pay rate in $'s/hr and the number of hours." << '\n';

cin >> DolPrHr >> hours;
if(hours < OTLIMIT)
    grssPay = DolPrHr * hours;
else
    oTHour = DolPrHr * (hours - 40); // OTHours does not include 40 non-OT hours
    grssPay = (DolPrHr * hours) + oTHour;

cout << showpoint << setprecision(5) << "Paycheck = $ " << grssPay;

return 0;
    
}