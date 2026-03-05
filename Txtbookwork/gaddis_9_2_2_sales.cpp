/*
 Author: Mona Ramirez
 Date: 02/26/2026
 Purpose: program predicts how much revenue the East Coast Division of a company will generate if the company has 8.6 million in sales
          that year (assuming that 58% of the companys total sales are attributed to the EC divison)
*/

#include <iostream> 

using namespace std;

int main()
{

    float revTotal {8.6e6f},
          revEC {0},
          eCPrcnt {0.58f};

    revEC = revTotal * eCPrcnt; // calculation to determine EC contribution

    cout << "Yearly Total Revenue: $ " << revTotal << '\n' << "East-Coast Division Attribution: " << eCPrcnt * 100 << '%'  //eCPrcnt converted to whole #
    << '\n' << "Yearly Total Revenue Generated From EC Division: $ " << revEC << '\n';                                      

    return 0;
    
}