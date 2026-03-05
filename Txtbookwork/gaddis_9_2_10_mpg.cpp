/*
 Author: Mona Ramirez
 Date: 02/26/2026
 Purpose: program which calculates the mpg of a car with a 25 gallon gas tank and a maximum distance of 375 miles
*/

#include <iostream>

using namespace std;

int main()
{

    float gasTank{25},
          maxDist{375},
          mpg{0};

    mpg = maxDist/gasTank;      // mpg calculation

    cout << "Fuel Capacity: " << gasTank << " gal" << '\n' << "Maximum Distance: " << maxDist << " miles" << '\n'
    << "Estimated mpg: " << mpg << '\n';

    return 0;

}