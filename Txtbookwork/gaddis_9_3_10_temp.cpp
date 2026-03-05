/*
File: gaddis_9_3_10_temp.cpp
Author: Mona Ramirez
Date: 03/03/26
Purpose: program which converts input fahrenheit temperature to celsius
*/
#include<iostream>
#include<iomanip>

using namespace std;

int main()
{

    float fahr{0},
          celsius{0};

    cout << "Temperature Converter" << '\n' << "Input Degrees Fahrenheit" <<
    '\n';

    cin >> fahr;
    celsius =  (5.f / 9.f) * (fahr - 32.f); // f to c conversion equation

    cout << showpoint << setprecision(4) << fahr << " Degrees Fahrenheit = "
    << celsius << " Degrees Centigrade";

    return 0;

}