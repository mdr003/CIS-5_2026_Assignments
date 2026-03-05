/*
File: gaddis_9_3_8_insurance.cpp
Author: Mona Ramirez
Date: 03/03/26
Purpose: program which calculates the minimum amount of insurance a user should
purchase for their property based off of the input replacement cost of their
property
*/
#include <iostream>
#include <iomanip>

using namespace std;

int main()
{

    const float RECPRCT {.8}; // Recommended Percentage (80% value)

    float propVal{0},
          minInsur{0};

    cout << "Insurance Calculator" << '\n' << "How much is your house worth?"
    << '\n';

    cin >> propVal;
    minInsur = propVal * RECPRCT;

    cout << "You need $" << minInsur << " of insurance.";

    return 0;

}