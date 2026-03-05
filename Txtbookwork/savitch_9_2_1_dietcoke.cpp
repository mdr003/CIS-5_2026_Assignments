/*
File: savitch_9_2_1_dietcoke.cpp
Author: Mona Ramirez
Date: 03/03/26
Purpose: Find the maximum amount of diet soda a person can drink by the time
they reach their ideal weight without dying 
*/
#include <iostream>

using namespace std;

int main()
{

    const float SWTAMT {0.001f};
    const float LTHLPT {((5.f/35.f) * 100) * 0.01}; // % calculation based on lethal amount for rat

    float frndWp{0},
          frndWg{0},
          swtPCan{350 * SWTAMT}, //calculation to determine grams of sweetner in can of 350g
          frndMxG{0};
    
    cin >> frndWp; 

    frndWg = frndWp * 453.59237; //converting input of pounds to grams
    frndMxG = (frndWg * LTHLPT);

    cout << frndWg << ' ' << swtPCan << ' ' << frndMxG << '\n';

    // Maybe rename some variables to be more distinctive.
    // trying to find amount of sweetner in grams that would be required to kill friend.
    // re-examine what maxPrcnt's actually doing to get the maximum percentage of sweetner required
    // to kill your friend (missing any variables to determine maximum amount?)

    return 0;

}