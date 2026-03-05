/*
 Author: Mona Ramirez
 Date: 02/26/2026
 Purpose: program finds the average of the numbers 28, 32, 37, 24, and 33
*/

#include <iostream>

using namespace std;

int main()

{
    float num1 {28},
          num2 {32},
          num3 {37},
          num4 {24},
          num5 {33},
          sum {0};

    sum = num1 + num2 + num3 + num4 + num5; 

    cout << "The average of 28, 32, 37, 24, and 33 is: " << sum/5 << '\n';

    return 0;

}