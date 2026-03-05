/*
File: gaddis_9_3_3_average.cpp
Name: Mona Ramirez
Date: 03/03/26
Purpose: program that prompts for and the calculates the average of five
user inputted numbers
*/
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{

float num1{0},
    num2{0},
    num3{0},
    num4{0},
    num5{0},
    average{0};

cout << "Input 5 numbers to average." << '\n';
cin >> num1 >> num2 >> num3 >> num4 >> num5;
average = (num1 + num2 + num3 + num4 + num5) / 5;
cout << "The average = " << showpoint << setprecision(2) << average; 

return 0;

}