/*
 Author: Mona Ramirez
 Date: 02/24/2026
 Purpose: program which determines and displays how many bytes the data types char, int, float, and double use
*/

#include <iostream>

using namespace std;

int main()
{

    cout << "# of bytes used by char: " << sizeof(char) << '\n'
         << "# of bytes used by int: " << sizeof(int) << '\n'
         << "# of bytes used by float: " << sizeof(float) << '\n'
         << "# of bytes used by double: " << sizeof(double) << '\n';

    return 0;

}