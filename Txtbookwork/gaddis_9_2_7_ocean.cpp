/*
 Author: Mona Ramirez
 Date: 02/24/2026
 Purpose: Program calculates and displays the increase in the oceans water level throughout the 
          course of 5, 7, & 10 years.
*/

#include <iostream>

using namespace std;

int main()
{

float seaLvR (1.5);     // sea level rises by 1.5mm annually

float seaLv5{seaLvR * 5},
      seaLv7{seaLvR * 7},
      seaLv10{seaLvR * 10};

cout << "Sea level will rise by about: " << seaLv5 << " mm in 5 years." << '\n'
<< "Sea level will rise by about: " << seaLv7 << " mm in 7 years." << '\n'
<< "Sea level will rise by about: " << seaLv10 << " mm in 10 years." << '\n';

return 0;

}