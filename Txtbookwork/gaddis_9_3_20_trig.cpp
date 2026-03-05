/*
File: gaddis_9_3_20_trig.cpp
Author: Mona Ramirez
Date: 03/03/26
Purpose: program which calculates the sine, cosine and tangent of an user-
inputted angle (entered in degrees)
*/
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const float RTD{M_PI/180};

int main()
{

    float angle{},
          rad{};

    cout << "Calculate trig functions" << '\n' << "Input the angle in degrees"
    << '\n';

    cin >> angle;
    rad = angle * RTD;
 
    cout << setprecision(4);
    cout <<  "sin(" << angle << ") = " << showpoint << sin(rad) << noshowpoint << '\n';
    cout <<  "cos(" << angle << ") = " << showpoint << cos(rad) << noshowpoint << '\n';
    cout <<  "tan(" << angle << ") = " << showpoint << setprecision(5) <<tan(rad);
    
    //prints wrong calculations for cos, sin, & tan

    return 0;

}