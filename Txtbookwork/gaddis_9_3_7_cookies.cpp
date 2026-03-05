/*
File: gaddis_9_3_7_cookies.cpp
Author: Mona Ramirez
Date: 03/03/26
Purpose: Program which calculates the amount of calories a user consumed in
cookies based off of the cookie bag's nutrition label (300 calories per
serving, 10 servings per bag of 40 cookies)
*/
#include <iostream>

using namespace std;

int main()
{

int ckiesE{0},
    ckiesC{75}, //amount of calories per individual cookie based off info
    calTot{0};

    cout << "Calorie Counter" << '\n' << "How many cookies did you eat?"
    << '\n';

    cin >> ckiesE;
    calTot = ckiesE * ckiesC;

    cout << "You consumed " << calTot << " calories.";

return 0;

}
