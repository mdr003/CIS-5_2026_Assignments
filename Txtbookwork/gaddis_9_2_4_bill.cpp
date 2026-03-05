/*
 Author: Mona Ramirez
 Date: 02/24/2026
 Purpose: program which calculates and displays the sales tax, tip, and total cost of a restaurant bill
          with a meal charge of $88.67
*/

#include <iostream>

using namespace std;

int main()
{

      float mlChrg {88.67},            // sales tax is 6.75%, tip is 20%
          saleTax {0.0675},
          tip {0.2};

      float mlChTx {mlChrg * saleTax}, // declare & calculate the tax, tip, & total bill amounts
          mlChTp {mlChrg * tip},
          mlChTtl {mlChrg + mlChTp + mlChTx};

      cout << "Meal Charge: " << mlChrg << '\n' << "Sales Tax: " << mlChTx << '\n'
      << "Tip: " << mlChTp << '\n' << "Total Bill: " << mlChTtl << '\n';

      return 0;

}