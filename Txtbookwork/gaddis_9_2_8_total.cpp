/*
 Author: Mona Ramirez
 Date: 02/26/2026
 Purpose: program which displays the price of five items, the subtotal, the sales tax amount (of 7%), and the total itself.
*/

#include <iostream>

using namespace std;

int main()
{
    float item1{15.95},
          item2{24.95},
          item3{6.95},
          item4{12.95},
          item5{3.95};

    float subTtl{item1 + item2 + item3 + item4 + item5},
          saleTax{subTtl * 0.07f},                      
          total{subTtl + saleTax};

    cout << "Item#1: " << item1 << '\n' << "Item#2: " << item2 << '\n' << "Item#3: " << item3 << '\n' << "Item#4: " << item4 << '\n'
    << "Item#5: " << item5 << '\n';

     cout << "subtotal: " << subTtl << '\n' << "sales tax amount: " << saleTax << '\n' << "total amount: " << total << '\n';

    return 0;

}