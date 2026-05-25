/*
  File: crazyeights_v5.cpp
  Author: Mona Ramirez
  Date: 5/23/26
  Purpose: program which generates a 52-set deck of playing cards, and two hands of seven cards.
           Then assigns a value equal to each hand per the rules of crazy-eights. Program randomly decides a
           winner of a "game" and transfers the value of the opposing players hand to their score. The user can bet
           on the outcome of a game which is saved between game sessions.

           Version 5 adds new comments and removes old/legacy comments. Also fixes horrific formatting issues.
 */
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cmath>

using namespace std;

int main()
{

    const short TTLDECK{52};    //52 deck of playing cards, amount of cards in a deck is unchanging

    short choice1{},    //input variable which determines the action from main menu via if statements and do-while loop
        choice2{},      //input variable which determines whether to replay the simulation via do-while loop
        plyrCh{},       //input variable for choosing player in Bet Mode
        usrWC{},        //variable which keeps track of which player won in Bet Mode
        gmCount{1};     //variable which keeps track of the number of rounds

    int card{};

    //all unsigned shorts of the format P*CV* are used for pulling a random "card" from the file, being
    //assigned a value equating to the position of a card in a sorted 52 deck of playing cards

    //these variables are recycled later in the program for holding the actual face values of the
    //cards, and utilized when calculating the values of the hands

    //p*Total & p*TTemp variables keep track of and are used in the calculations of the total value
    //of player's hand

    unsigned short p1CV1,
        p1CV2,
        p1CV3,
        p1CV4,
        p1CV5,
        p1CV6,
        p1CV7,

        p2CV1,
        p2CV2,
        p2CV3,
        p2CV4,
        p2CV5,
        p2CV6,
        p2CV7,
        p1Total{},
        p2Total{},
        p1TTemp{},
        p2TTemp{},
        bChoice{},  //input variable for determing which player to bet on in Bet Mode
        winLose;    //variable which is used when determining the outcome of a game

    char rank[]{"A23456789TJQK"},   //holds the ranks of cards
        suit[]{"SDCH"};             //holds the suits of cards

    //variables of the format plyr*C* are used for holding the strings containing the visual representtion
    //of the cards

    //they are later used for determining the values of the cards by reading the first position of
    //their string (contains their rank)


    string crdFill{"  "},       //two blankspaces hold the rank & suit respectively
        fileNm{"deck52.txt"},   //file name for the file which holds all of the cards
        cardIn,                 // string which holds the line read from deck52.txt
        plyr1C1,
        plyr1C2,
        plyr1C3,
        plyr1C4,
        plyr1C5,
        plyr1C6,
        plyr1C7,

        plyr2C1,
        plyr2C2,
        plyr2C3,
        plyr2C4,
        plyr2C5,
        plyr2C6,
        plyr2C7;

    fstream fileout,
        input;

    bool bMode{};   //bool variable, used for determining whether the user is in Bet Mode or not

    float usrAmt{}, //value which stores the users balance in Bet Mode
        betAmt{};   //value which stores the users wager in Bet Mode

    srand(static_cast<unsigned int>(time(0)));  //sets a random value seed based off of the current time


    //project consists of two long do-while loops, one which controls the main menu, and another
    //where the actual simulation takes place. A few smaller ones are present, one which controls
    //user action in Bet Mode, and several other which loop until different values are assigned to their
    //respecitve p*CV* variables

    //should the user select Bet Mode from the main menu the bMode variable is set to true, and
    //the usrAmt variable is set to 100. Acting as a sort of reset for Bet Mode should a user either
    //wish to restart their balance from the beginning or be forced to restart after having depleted
    //their balance

    do
    {
        cout << "8====================================8" << '\n';
        cout << "|       Crazy-Eights Simulator       |" << '\n';
        cout << "8====================================8" << '\n'
             << '\n';

        cout << "8====================================8" << '\n';
        cout << "|  Please input your selection as a  |" << '\n';
        cout << "|          single integer...         |" << '\n';
        cout << "|                                    |" << '\n';
        cout << "8====================================8" << '\n'
             << '\n';

        cout << "8====================================8" << '\n';
        cout << "| 1.) Run Simulation                 |" << '\n';
        cout << "| 2.) Run Simulation in Betting Mode |" << '\n';
        cout << "| 3.) Help                           |" << '\n';
        cout << "| 0.) Quit                           |" << '\n';
        cout << "8====================================8" << '\n';

        cin >> choice1;

        cout << '\n';

        if (choice1 == 1)
        {
            bMode = false;
        }
        if (choice1 == 2)
        {
            bMode = true;
            usrAmt = 100;
        }
        if (choice1 == 3)
        {
            cout << "8=========================================================================================8" << '\n';
            cout << "|  This program simulates a game of Crazy-Eights between two players, both of whom draw   |" << '\n';
            cout << "|  seven cards at the beginning of the game and, as assumed by this simulation, end each  |" << '\n';
            cout << "|  round with one player holding seven cards in their hand (or both in the case of the    |" << '\n';
            cout << "|  deck being exhausted). The simulation continues for the entirety of a game, at which   |" << '\n';
            cout << "|  point the user has the opportunity to run the simulation again or return to the main   |" << '\n';
            cout << "|  menu.                                                                                  |" << '\n';
            cout << "|                                                                                         |" << '\n';
            cout << "|  This program also features an interactive \"Betting Mode\" in which users can wager      |" << '\n';
            cout << "|  from a starting balance of $100.00 on the outcome of a round, recieving double +       |" << '\n';
            cout << "|  their wager if their chosen player wins. The balance is reset upon returning to the    |" << '\n';
            cout << "|  main menu. Betting Mode will also be disabled should the player lose all their money,  |" << '\n';
            cout << "|  and must be reset from the main menu.                                                  |" << '\n';
            cout << "|                                                                                         |" << '\n';
            cout << "8=========================================================================================8" << '\n';
        }
        if (choice1 == 1 || choice1 == 2)
            do
            {
                fileout.open(fileNm, ios::out);

                // for loop inputs the rank & suit of the card into the string crdFill, then proceeds to print
                // crdFill and a newline into deck52.dat
                // crdFill is overwritten with a new rank & suit with every pass of the for loop

                // the rank is determined by the counter modded by 13, the suit by the counter divided by 13
                //(13 representing the number of cards in a single suit)

                // card modded by thirteen produces the remainder(an incrementing number from 0 to 13)
                // until it encounters a number it divides completely (13,26,39,etc) at which point it resets

                // card divided by 13 will only produce a number once card reaches a high enough to divide evenly
                //"increments" upon card reaching a evenly divisible sum (13,26,39,yaddayadda)

                for (unsigned char card = 0; card < TTLDECK; card++)
                {
                    crdFill[0] = rank[card % 13];
                    crdFill[1] = suit[card / 13];
                    fileout << crdFill << '\n';
                }

                // 52 Deck of cards printed, closing file

                fileout.close();

                for (char pH = 0; p1Total < 100 && p2Total < 100; ++gmCount) // formatting issue, for loop doesn't seem to run right unless all portions are filled out
                {
                    input.open(fileNm.c_str(), ios::in);

                    // GENERATING PLAYER 1'S HAND

                    p1CV1 = rand() % TTLDECK + 1;

                    do
                    {
                        p1CV2 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV2);

                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp{p1CV1};
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    do
                    {
                        p1CV3 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV3 || p1CV2 == p1CV3);

                    if (p1CV2 > p1CV3)
                    {
                        unsigned short temp = p1CV2;
                        p1CV2 = p1CV3;
                        p1CV3 = temp;
                    }
                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp = p1CV1;
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    do
                    {
                        p1CV4 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV4 || p1CV2 == p1CV4 || p1CV3 == p1CV4);

                    if (p1CV3 > p1CV4)
                    {
                        unsigned short temp = p1CV3;
                        p1CV3 = p1CV4;
                        p1CV4 = temp;
                    }
                    if (p1CV2 > p1CV3)
                    {
                        unsigned short temp = p1CV2;
                        p1CV2 = p1CV3;
                        p1CV3 = temp;
                    }
                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp = p1CV1;
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    do
                    {
                        p1CV5 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV5 || p1CV2 == p1CV5 || p1CV3 == p1CV5 || p1CV4 == p1CV5);

                    if (p1CV4 > p1CV5)
                    {
                        unsigned short temp = p1CV4;
                        p1CV4 = p1CV5;
                        p1CV5 = temp;
                    }
                    if (p1CV3 > p1CV4)
                    {
                        unsigned short temp = p1CV3;
                        p1CV3 = p1CV4;
                        p1CV4 = temp;
                    }
                    if (p1CV2 > p1CV3)
                    {
                        unsigned short temp = p1CV2;
                        p1CV2 = p1CV3;
                        p1CV3 = temp;
                    }
                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp = p1CV1;
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    do
                    {
                        p1CV6 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV6 || p1CV2 == p1CV6 || p1CV3 == p1CV6 || p1CV4 == p1CV6 || p1CV5 == p1CV6);

                    if (p1CV5 > p1CV6)
                    {
                        unsigned short temp = p1CV5;
                        p1CV5 = p1CV6;
                        p1CV6 = temp;
                    }
                    if (p1CV4 > p1CV5)
                    {
                        unsigned short temp = p1CV4;
                        p1CV4 = p1CV5;
                        p1CV5 = temp;
                    }
                    if (p1CV3 > p1CV4)
                    {
                        unsigned short temp = p1CV3;
                        p1CV3 = p1CV4;
                        p1CV4 = temp;
                    }
                    if (p1CV2 > p1CV3)
                    {
                        unsigned short temp = p1CV2;
                        p1CV2 = p1CV3;
                        p1CV3 = temp;
                    }
                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp = p1CV1;
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    do
                    {
                        p1CV7 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p1CV7 || p1CV2 == p1CV7 || p1CV3 == p1CV7 || p1CV4 == p1CV7 || p1CV5 == p1CV7 || p1CV6 == p1CV7);

                    if (p1CV6 > p1CV7)
                    {
                        unsigned short temp = p1CV6;
                        p1CV6 = p1CV7;
                        p1CV7 = temp;
                    }
                    if (p1CV5 > p1CV6)
                    {
                        unsigned short temp = p1CV5;
                        p1CV5 = p1CV6;
                        p1CV6 = temp;
                    }
                    if (p1CV4 > p1CV5)
                    {
                        unsigned short temp = p1CV4;
                        p1CV4 = p1CV5;
                        p1CV5 = temp;
                    }
                    if (p1CV3 > p1CV4)
                    {
                        unsigned short temp = p1CV3;
                        p1CV3 = p1CV4;
                        p1CV4 = temp;
                    }
                    if (p1CV2 > p1CV3)
                    {
                        unsigned short temp = p1CV2;
                        p1CV2 = p1CV3;
                        p1CV3 = temp;
                    }
                    if (p1CV1 > p1CV2)
                    {
                        unsigned short temp = p1CV1;
                        p1CV1 = p1CV2;
                        p1CV2 = temp;
                    }

                    // GENERATING PLAYER 2'S HAND

                    do
                    {
                        p2CV1 = rand() % TTLDECK + 1;
                    } while (p1CV1 == p2CV1 || p1CV2 == p2CV1 || p1CV3 == p2CV1 || p1CV4 == p2CV1 || p1CV5 == p2CV1 || p1CV6 == p2CV1 || p1CV7 == p2CV1);

                    do
                    {
                        p2CV2 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV2 || p1CV1 == p2CV2 || p1CV2 == p2CV2 || p1CV3 == p2CV2 || p1CV4 == p2CV2 || p1CV5 == p2CV2 || p1CV6 == p2CV2 || p1CV7 == p2CV2);

                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp{p2CV1};
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    do
                    {
                        p2CV3 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV3 || p2CV2 == p2CV3 || p1CV1 == p2CV3 || p1CV2 == p2CV3 || p1CV3 == p2CV3 || p1CV4 == p2CV3 || p1CV5 == p2CV3 || p1CV6 == p2CV3 || p1CV7 == p2CV3);

                    if (p2CV2 > p2CV3)
                    {
                        unsigned short temp = p2CV2;
                        p2CV2 = p2CV3;
                        p2CV3 = temp;
                    }
                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp = p2CV1;
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    do
                    {
                        p2CV4 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV4 || p2CV2 == p2CV4 || p2CV3 == p2CV4 || p1CV1 == p2CV4 || p1CV2 == p2CV4 || p1CV3 == p2CV4 || p1CV4 == p2CV4 || p1CV5 == p2CV4 || p1CV6 == p2CV4 || p1CV7 == p2CV4);

                    if (p2CV3 > p2CV4)
                    {
                        unsigned short temp = p2CV3;
                        p2CV3 = p2CV4;
                        p2CV4 = temp;
                    }
                    if (p2CV2 > p2CV3)
                    {
                        unsigned short temp = p2CV2;
                        p2CV2 = p2CV3;
                        p2CV3 = temp;
                    }
                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp = p2CV1;
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    do
                    {
                        p2CV5 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV5 || p2CV2 == p2CV5 || p2CV3 == p2CV5 || p2CV4 == p2CV5 || p1CV1 == p2CV5 || p1CV2 == p2CV5 || p1CV3 == p2CV5 || p1CV4 == p2CV5 || p1CV5 == p2CV5 || p1CV6 == p2CV5 || p1CV7 == p2CV5);

                    if (p2CV4 > p2CV5)
                    {
                        unsigned short temp = p2CV4;
                        p2CV4 = p2CV5;
                        p2CV5 = temp;
                    }
                    if (p2CV3 > p2CV4)
                    {
                        unsigned short temp = p2CV3;
                        p2CV3 = p2CV4;
                        p2CV4 = temp;
                    }
                    if (p2CV2 > p2CV3)
                    {
                        unsigned short temp = p2CV2;
                        p2CV2 = p2CV3;
                        p2CV3 = temp;
                    }
                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp = p2CV1;
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    do
                    {
                        p2CV6 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV6 || p2CV2 == p2CV6 || p2CV3 == p2CV6 || p2CV4 == p2CV6 || p2CV5 == p2CV6 || p1CV1 == p2CV6 || p1CV2 == p2CV6 || p1CV3 == p2CV6 || p1CV4 == p2CV6 || p1CV5 == p2CV6 || p1CV6 == p2CV6 || p1CV7 == p2CV6);

                    if (p2CV5 > p2CV6)
                    {
                        unsigned short temp = p2CV5;
                        p2CV5 = p2CV6;
                        p2CV6 = temp;
                    }
                    if (p2CV4 > p2CV5)
                    {
                        unsigned short temp = p2CV4;
                        p2CV4 = p2CV5;
                        p2CV5 = temp;
                    }
                    if (p2CV3 > p2CV4)
                    {
                        unsigned short temp = p2CV3;
                        p2CV3 = p2CV4;
                        p2CV4 = temp;
                    }
                    if (p2CV2 > p2CV3)
                    {
                        unsigned short temp = p2CV2;
                        p2CV2 = p2CV3;
                        p2CV3 = temp;
                    }
                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp = p2CV1;
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    do
                    {
                        p2CV7 = rand() % TTLDECK + 1;
                    } while (p2CV1 == p2CV7 || p2CV2 == p2CV7 || p2CV3 == p2CV7 || p2CV4 == p2CV7 || p2CV5 == p2CV7 || p2CV6 == p2CV7 || p1CV1 == p2CV7 || p1CV2 == p2CV7 || p1CV3 == p2CV7 || p1CV4 == p2CV7 || p1CV5 == p2CV7 || p1CV6 == p2CV7 || p1CV7 == p2CV7);

                    if (p2CV6 > p2CV7)
                    {
                        unsigned short temp = p2CV6;
                        p2CV6 = p2CV7;
                        p2CV7 = temp;
                    }
                    if (p2CV5 > p2CV6)
                    {
                        unsigned short temp = p2CV5;
                        p2CV5 = p2CV6;
                        p2CV6 = temp;
                    }
                    if (p2CV4 > p2CV5)
                    {
                        unsigned short temp = p2CV4;
                        p2CV4 = p2CV5;
                        p2CV5 = temp;
                    }
                    if (p2CV3 > p2CV4)
                    {
                        unsigned short temp = p2CV3;
                        p2CV3 = p2CV4;
                        p2CV4 = temp;
                    }
                    if (p2CV2 > p2CV3)
                    {
                        unsigned short temp = p2CV2;
                        p2CV2 = p2CV3;
                        p2CV3 = temp;
                    }
                    if (p2CV1 > p2CV2)
                    {
                        unsigned short temp = p2CV1;
                        p2CV1 = p2CV2;
                        p2CV2 = temp;
                    }

                    // going forward just run a pointer through an array's index to track which cards have been drawn.
                    // output of cards into a file(shuffling of deck) would have to be randomized.

                    // output fine, issue with generating the cards where it would generate duplicate values

                    for (int card = 1; card <= TTLDECK; card++)
                    {
                        input >> cardIn;
                        if (p1CV1 == card)
                            plyr1C1 = cardIn;
                        if (p1CV2 == card)
                            plyr1C2 = cardIn;
                        if (p1CV3 == card)
                            plyr1C3 = cardIn;
                        if (p1CV4 == card)
                            plyr1C4 = cardIn;
                        if (p1CV5 == card)
                            plyr1C5 = cardIn;
                        if (p1CV6 == card)
                            plyr1C6 = cardIn;
                        if (p1CV7 == card)
                            plyr1C7 = cardIn;

                        if (p2CV1 == card)
                            plyr2C1 = cardIn;
                        if (p2CV2 == card)
                            plyr2C2 = cardIn;
                        if (p2CV3 == card)
                            plyr2C3 = cardIn;
                        if (p2CV4 == card)
                            plyr2C4 = cardIn;
                        if (p2CV5 == card)
                            plyr2C5 = cardIn;
                        if (p2CV6 == card)
                            plyr2C6 = cardIn;
                        if (p2CV7 == card)
                            plyr2C7 = cardIn;
                    }

                    cout << '\n'
                         << "ROUND " << gmCount << '\n';

                    cout << "PLAYER ONE'S HAND:" << '\n';

                    cout << setw(3) << plyr1C1
                         << setw(3) << plyr1C2
                         << setw(3) << plyr1C3
                         << setw(3) << plyr1C4
                         << setw(3) << plyr1C5
                         << setw(3) << plyr1C6
                         << setw(3) << plyr1C7 << '\n';

                    cout << "PLAYER TWO'S HAND:" << '\n';

                    cout << setw(3) << plyr2C1
                         << setw(3) << plyr2C2
                         << setw(3) << plyr2C3
                         << setw(3) << plyr2C4
                         << setw(3) << plyr2C5
                         << setw(3) << plyr2C6
                         << setw(3) << plyr2C7 << '\n'
                         << '\n';

                    // ASSIGNING VALUE TO CARDS DRAWN 

                    // cases 'T' - 'K' fall through, as in Crazy Eights all of those cards share the same value

                    // ASSIGNING FACE VALUES TO PLAYER 1'S HAND

                    switch (plyr1C1[0])
                    {
                    case 'A':
                        p1CV1 = 1;
                        break;
                    case '2':
                        p1CV1 = 2;
                        break;
                    case '3':
                        p1CV1 = 3;
                        break;
                    case '4':
                        p1CV1 = 4;
                        break;
                    case '5':
                        p1CV1 = 5;
                        break;
                    case '6':
                        p1CV1 = 6;
                        break;
                    case '7':
                        p1CV1 = 7;
                        break;
                    case '8':
                        p1CV1 = 50;
                        break;
                    case '9':
                        p1CV1 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV1 = 10;
                        break;
                    }

                    switch (plyr1C2[0])
                    {
                    case 'A':
                        p1CV2 = 1;
                        break;
                    case '2':
                        p1CV2 = 2;
                        break;
                    case '3':
                        p1CV2 = 3;
                        break;
                    case '4':
                        p1CV2 = 4;
                        break;
                    case '5':
                        p1CV2 = 5;
                        break;
                    case '6':
                        p1CV2 = 6;
                        break;
                    case '7':
                        p1CV2 = 7;
                        break;
                    case '8':
                        p1CV2 = 50;
                        break;
                    case '9':
                        p1CV2 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV2 = 10;
                        break;
                    }

                    switch (plyr1C3[0])
                    {
                    case 'A':
                        p1CV3 = 1;
                        break;
                    case '2':
                        p1CV3 = 2;
                        break;
                    case '3':
                        p1CV3 = 3;
                        break;
                    case '4':
                        p1CV3 = 4;
                        break;
                    case '5':
                        p1CV3 = 5;
                        break;
                    case '6':
                        p1CV3 = 6;
                        break;
                    case '7':
                        p1CV3 = 7;
                        break;
                    case '8':
                        p1CV3 = 50;
                        break;
                    case '9':
                        p1CV3 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV3 = 10;
                        break;
                    }

                    switch (plyr1C4[0])
                    {
                    case 'A':
                        p1CV4 = 1;
                        break;
                    case '2':
                        p1CV4 = 2;
                        break;
                    case '3':
                        p1CV4 = 3;
                        break;
                    case '4':
                        p1CV4 = 4;
                        break;
                    case '5':
                        p1CV4 = 5;
                        break;
                    case '6':
                        p1CV4 = 6;
                        break;
                    case '7':
                        p1CV4 = 7;
                        break;
                    case '8':
                        p1CV4 = 50;
                        break;
                    case '9':
                        p1CV4 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV4 = 10;
                        break;
                    }

                    switch (plyr1C5[0])
                    {
                    case 'A':
                        p1CV5 = 1;
                        break;
                    case '2':
                        p1CV5 = 2;
                        break;
                    case '3':
                        p1CV5 = 3;
                        break;
                    case '4':
                        p1CV5 = 4;
                        break;
                    case '5':
                        p1CV5 = 5;
                        break;
                    case '6':
                        p1CV5 = 6;
                        break;
                    case '7':
                        p1CV5 = 7;
                        break;
                    case '8':
                        p1CV5 = 50;
                        break;
                    case '9':
                        p1CV5 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV5 = 10;
                        break;
                    }

                    switch (plyr1C6[0])
                    {
                    case 'A':
                        p1CV6 = 1;
                        break;
                    case '2':
                        p1CV6 = 2;
                        break;
                    case '3':
                        p1CV6 = 3;
                        break;
                    case '4':
                        p1CV6 = 4;
                        break;
                    case '5':
                        p1CV6 = 5;
                        break;
                    case '6':
                        p1CV6 = 6;
                        break;
                    case '7':
                        p1CV6 = 7;
                        break;
                    case '8':
                        p1CV6 = 50;
                        break;
                    case '9':
                        p1CV6 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV6 = 10;
                        break;
                    }

                    switch (plyr1C7[0])
                    {
                    case 'A':
                        p1CV7 = 1;
                        break;
                    case '2':
                        p1CV7 = 2;
                        break;
                    case '3':
                        p1CV7 = 3;
                        break;
                    case '4':
                        p1CV7 = 4;
                        break;
                    case '5':
                        p1CV7 = 5;
                        break;
                    case '6':
                        p1CV7 = 6;
                        break;
                    case '7':
                        p1CV7 = 7;
                        break;
                    case '8':
                        p1CV7 = 50;
                        break;
                    case '9':
                        p1CV7 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p1CV7 = 10;
                        break;
                    }

                    // ASSIGNING FACE VALUES TO PLAYER 2'S HAND

                    switch (plyr2C1[0])
                    {
                    case 'A':
                        p2CV1 = 1;
                        break;
                    case '2':
                        p2CV1 = 2;
                        break;
                    case '3':
                        p2CV1 = 3;
                        break;
                    case '4':
                        p2CV1 = 4;
                        break;
                    case '5':
                        p2CV1 = 5;
                        break;
                    case '6':
                        p2CV1 = 6;
                        break;
                    case '7':
                        p2CV1 = 7;
                        break;
                    case '8':
                        p2CV1 = 50;
                        break;
                    case '9':
                        p2CV1 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV1 = 10;
                        break;
                    }

                    switch (plyr2C2[0])
                    {
                    case 'A':
                        p2CV2 = 1;
                        break;
                    case '2':
                        p2CV2 = 2;
                        break;
                    case '3':
                        p2CV2 = 3;
                        break;
                    case '4':
                        p2CV2 = 4;
                        break;
                    case '5':
                        p2CV2 = 5;
                        break;
                    case '6':
                        p2CV2 = 6;
                        break;
                    case '7':
                        p2CV2 = 7;
                        break;
                    case '8':
                        p2CV2 = 50;
                        break;
                    case '9':
                        p2CV2 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV2 = 10;
                        break;
                    }

                    switch (plyr2C3[0])
                    {
                    case 'A':
                        p2CV3 = 1;
                        break;
                    case '2':
                        p2CV3 = 2;
                        break;
                    case '3':
                        p2CV3 = 3;
                        break;
                    case '4':
                        p2CV3 = 4;
                        break;
                    case '5':
                        p2CV3 = 5;
                        break;
                    case '6':
                        p2CV3 = 6;
                        break;
                    case '7':
                        p2CV3 = 7;
                        break;
                    case '8':
                        p2CV3 = 50;
                        break;
                    case '9':
                        p2CV3 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV3 = 10;
                        break;
                    }

                    switch (plyr2C4[0])
                    {
                    case 'A':
                        p2CV4 = 1;
                        break;
                    case '2':
                        p2CV4 = 2;
                        break;
                    case '3':
                        p2CV4 = 3;
                        break;
                    case '4':
                        p2CV4 = 4;
                        break;
                    case '5':
                        p2CV4 = 5;
                        break;
                    case '6':
                        p2CV4 = 6;
                        break;
                    case '7':
                        p2CV4 = 7;
                        break;
                    case '8':
                        p2CV4 = 50;
                        break;
                    case '9':
                        p2CV4 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV4 = 10;
                        break;
                    }

                    switch (plyr2C5[0])
                    {
                    case 'A':
                        p2CV5 = 1;
                        break;
                    case '2':
                        p2CV5 = 2;
                        break;
                    case '3':
                        p2CV5 = 3;
                        break;
                    case '4':
                        p2CV5 = 4;
                        break;
                    case '5':
                        p2CV5 = 5;
                        break;
                    case '6':
                        p2CV5 = 6;
                        break;
                    case '7':
                        p2CV5 = 7;
                        break;
                    case '8':
                        p2CV5 = 50;
                        break;
                    case '9':
                        p2CV5 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV5 = 10;
                        break;
                    }

                    switch (plyr2C6[0])
                    {
                    case 'A':
                        p2CV6 = 1;
                        break;
                    case '2':
                        p2CV6 = 2;
                        break;
                    case '3':
                        p2CV6 = 3;
                        break;
                    case '4':
                        p2CV6 = 4;
                        break;
                    case '5':
                        p2CV6 = 5;
                        break;
                    case '6':
                        p2CV6 = 6;
                        break;
                    case '7':
                        p2CV6 = 7;
                        break;
                    case '8':
                        p2CV6 = 50;
                        break;
                    case '9':
                        p2CV6 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV6 = 10;
                        break;
                    }

                    switch (plyr2C7[0])
                    {
                    case 'A':
                        p2CV7 = 1;
                        break;
                    case '2':
                        p2CV7 = 2;
                        break;
                    case '3':
                        p2CV7 = 3;
                        break;
                    case '4':
                        p2CV7 = 4;
                        break;
                    case '5':
                        p2CV7 = 5;
                        break;
                    case '6':
                        p2CV7 = 6;
                        break;
                    case '7':
                        p2CV7 = 7;
                        break;
                    case '8':
                        p2CV7 = 50;
                        break;
                    case '9':
                        p2CV7 = 9;
                        break;
                    case 'T':
                    case 'J':
                    case 'Q':
                    case 'K':
                        p2CV7 = 10;
                        break;
                    }

                    //tests for whether Betting Mode is true and runs a do-while loop that will continue until the player inputs a valid wager
                    //the calculation itself however is not performed until later in the program

                    if (bMode == true)
                    {
                        do
                        {
                            cout << showpoint << fixed << setprecision(2);
                            cout << "Please input the which player, Player (1), or Player (2), you would like to bet on. As well as the amount you would like to bet." << '\n';
                            cout << "You currently have $" << usrAmt << " to bet with." << '\n';
                            cin >> plyrCh >> betAmt;

                            if (betAmt > usrAmt||betAmt<=0)
                                cout << '\n'
                                     << "Error, You've either put an amount of money greater than what you currently have, or have entered an amount <=0." << '\n' << '\n';

                            if (betAmt <= usrAmt&&betAmt>0)
                                cout << "Bet Confirmed, betting $" << betAmt << " from your total of $" << usrAmt << '\n'
                                     << '\n';
                        } while (betAmt > usrAmt || betAmt <= 0);
                    }

                    //determing the outcome of the game...

                    //what calculations are performed on the players scores are determined through a series of if-statements, with
                    //an appending else statement assuming that the deck has been exhausted and that the players are holding hands
                    //of the same value

                    //the function fdim() is used for determining the difference between the two hands and 
                    //returning a positive value that can be added to the players total score

                    //a single if tests whether Bet Mode is on to determine whether it should change the usrWC variable
                    //which tracks which player won

                    winLose = rand() % 3 + 1;

                    if (winLose == 1)
                    {
                        cout << "Player 1 Wins! Transferring the value of Player 2's cards to Player 1!" << '\n'
                             << '\n';
                        p1Total += p2CV1 + p2CV2 + p2CV3 + p2CV4 + p2CV5 + p2CV6 + p2CV7;

                        if (bMode == true)
                            usrWC = 1;
                    }
                    else if (winLose == 2)
                    {
                        cout << "Player 2 Wins! Transferring the value of Player 1's cards to Player 2!" << '\n'
                             << '\n';
                        p2Total += p1CV1 + p1CV2 + p1CV3 + p1CV4 + p1CV5 + p1CV6 + p1CV7;

                        if (bMode == true)
                            usrWC = 2;
                    }

                    else if (winLose == 3 && p1CV1 + p1CV2 + p1CV3 + p1CV4 + p1CV5 + p1CV6 + p1CV7 < p2CV1 + p2CV2 + p2CV3 + p2CV4 + p2CV5 + p2CV6 + p2CV7)
                    {
                        p1TTemp += p1CV1 + p1CV2 + p1CV3 + p1CV4 + p1CV5 + p1CV6 + p1CV7;
                        p2TTemp += p2CV1 + p2CV2 + p2CV3 + p2CV4 + p2CV5 + p2CV6 + p2CV7;

                        cout << "The deck has been exhausted. Player 1 wins by default due to having the lowest hand!" << '\n'
                             << "Transferring the difference to Player 1's score..." << '\n'
                             << '\n';

                        p1Total += fdim(p2TTemp, p1TTemp);
                        p1TTemp = 0;
                        p2TTemp = 0;

                        if (bMode == true)
                            usrWC = 1;
                    }
                    else if (winLose == 3 && p1CV1 + p1CV2 + p1CV3 + p1CV4 + p1CV5 + p1CV6 + p1CV7 > p2CV1 + p2CV2 + p2CV3 + p2CV4 + p2CV5 + p2CV6 + p2CV7)
                    {
                        p1TTemp += p1CV1 + p1CV2 + p1CV3 + p1CV4 + p1CV5 + p1CV6 + p1CV7;
                        p2TTemp += p2CV1 + p2CV2 + p2CV3 + p2CV4 + p2CV5 + p2CV6 + p2CV7;

                        cout << "The deck has been exhausted. Player 2 wins by default due to having the lowest hand!" << '\n'
                             << "Transferring the difference to Player 2's score..." << '\n'
                             << '\n';

                        p2Total += fdim(p1TTemp, p2TTemp);
                        p1TTemp = 0;
                        p2TTemp = 0;

                        if (bMode == true)
                            usrWC = 2;
                    }
                    else
                    {
                        cout << "The deck has been exhausted. Both players share the same value hand!" << '\n'
                             << "The round was a complete waste of everybody's time!" << '\n'
                             << '\n';

                        if (bMode == true)
                            usrWC = 3;
                    }

                    cout << "Player 1 Total: " << p1Total << '\n';
                    cout << "Player 2 Total: " << p2Total << '\n'
                         << '\n';


                    //after the round calculations have been made and the program is in Bet Mode
                    //calculations on the users balance based off of the results are made
                    
                    //at the end of the calculations a test is performed determing whether the player
                    //has spent their entire balance, and if so, sets the bMode variable to false

                    if (bMode == true)
                    {
                        if (usrWC == 1 && plyrCh == 1)
                        {
                            cout << '\n'
                                 << "Your chosen player has won the round! Earning you $" << betAmt * 2 << '.' << '\n'
                                 << '\n';
                            usrAmt += betAmt * 2;
                            cout << "You now have a total amount of $" << usrAmt << '.' << '\n';
                        }
                        else if (usrWC == 2 && plyrCh == 2)
                        {
                            cout << '\n'
                                 << "Your chosen player has won the round! Earning you $" << betAmt * 2 << '.' << '\n'
                                 << '\n';
                            usrAmt += betAmt * 2;
                            cout << "You now have a total amount of $" << usrAmt << '.' << '\n';
                        }
                        else if (usrWC == 3)
                        {
                            cout << '\n'
                                 << "Neither player has won this round... you retain your bet." << '\n'
                                 << '\n';
                        }
                        else
                        {
                            cout << '\n'
                                 << "Your chosen player has lost this round... Losing you $" << betAmt << '.' << '\n'
                                 << '\n';
                            usrAmt -= betAmt;
                            cout << "You now have a total amount of $" << usrAmt << '.' << '\n';
                        }

                        if (usrAmt <= 0.01)
                        {
                            cout << '\n'
                                 << "You've gone and busted my good man! Proceeding with simulation out of betting mode..." << '\n'
                                 << '\n';
                            bMode = false;
                        }
                    }

                    //file is closed, resetting the position within the file for the next run of the simulation

                    input.close();
                }

                //output the results of the completed game, give the user the decision to either run the simulation again,
                //or return to main menu

                if (p1Total > p2Total)
                {
                    gmCount > 1 ? gmCount -= 1 : gmCount = gmCount;

                    cout << "After " << gmCount << " rounds played, ";
                    cout << "Player 1 has won the simulation with a total of " << p1Total << " points!" << '\n'
                         << '\n';
                }
                else if (p2Total > p1Total)
                {
                    gmCount > 1 ? gmCount -= 1 : gmCount = gmCount;

                    cout << "After " << gmCount << " rounds played, ";
                    cout << "Player 2 has won the simulation with a total of " << p2Total << " points!" << '\n'
                         << '\n';
                }

                cout << "Simulation complete, return to main menu?" << '\n';

                if (bMode == true)
                {
                    cout << '\n'
                         << "WARNING: Returning to main menu will reset current betting data." << '\n';
                }

                cout << "Input 0 to return, input any other integer to run the simulation again." << '\n';


                //regardless of choice reset the values of variables which keep track of score and
                //the # of games

                gmCount = 1;
                p1Total = 0;
                p2Total = 0;

                cin >> choice2;

                cout << '\n';

            } while (choice2 != 0);

    } while (choice1 != 0);

    return 0;
}
