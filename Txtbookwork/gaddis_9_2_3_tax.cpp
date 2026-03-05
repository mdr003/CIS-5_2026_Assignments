/*
 Author: Mona Ramirez
 Date: 02/26/2026
 Purpose: program which calculates total sales tax of a $95 purchase, assuming there is a 4% state tax & a 2% county tax
*/

#include <iostream>

using namespace std;

int main()
{

    float prchas {95},              // purchase amount, state tax %, county tax %
          stateTx {0.04f},
          countTx {0.02f},
          sTxAmt {0},               // variables to store the amount due to the state & county, along with total sales tax
          cTxAmt {0},
          Txtotal {0};
          
    sTxAmt = prchas * stateTx;      // calculations for state tax amount, county tax amount, and sales tax total
    cTxAmt = prchas * countTx;
    Txtotal = sTxAmt + cTxAmt;

    cout << "State Tax Amount: $ " << sTxAmt << '\n' << "County Tax Amount: $ " << cTxAmt << '\n' << "Total Sales Tax: $ "
    << Txtotal << '\n';

        return 0;

}