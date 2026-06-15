/*

  File: crazyeightsgame_v7
  Author: Mona Ramirez
  Date: 06/13/26
  Purpose: game which is designed to emulate the card game crazy-eights.

           V7 includes a help screen displaying the basic rules of the game along with the implementation
           of a scoreboard system which utilizes default variables, selection sorting, and file input/output.

*/

#include <iostream> //provides cin & cout utilized throughout
#include <fstream>  //provides function for printing & reading 52_deck.txt file
#include <string>   //provides strings
#include <iomanip>  //provides setw function
#include <cstdlib>  //provides rand function(s) necessary for card shuffling
#include <vector>   //provides vectors and related functions utilized for player hands
#include <cmath>    //provides fdim function

using namespace std;

void mainMenu(); // main menu function

void gameHandler();

void plyrSetup(string &, string &);

void deckSetup(string[], short); // writes & prints cards to file then assigns the cards to an array calls the shuffle function
void shuffle(string[], short);   // randomly shuffles the values within the deck element

void roundSetup(string[], short, vector<string> &, vector<string> &, string[], short &, bool &); // assigns "cards" to two vectors representing starting player hands, assigns a single card to the pile and checks if it's an eight. should contain data subject to change each round

short gameMenu(string[], short, vector<string> &, vector<string> &, string[], short &, bool, string, string); // function which contains the round loop, breaks upon hand exhaustion or two passes

void drawAction(string[], short, vector<string> &, short &); // function which tests if the array deck indx == TTLDECK-1 if not, then increment the index by one and add it to the player who called the functions hand

void playAction(string[], short &, vector<string> &, char, bool &, short);
bool isCompat(string[], short, vector<string>, char, int);
void suitChange(string[], short); // function which displays instructions in output and recieves the input to change the top cards suit, processed via switch statement

void viewPile(string[], short, short);

void viewHand(vector<string>);

bool canPass(string pile[], short plIndx, short indx, vector<string> plyrHnd, char crzyRnk);

bool scoreCount(vector<string> &, vector<string> &, short &, short &, short, string, string, short, bool);
short cardCalc(vector<string>, bool);

void clearScreen();

void resultMenu(short, short, string, string, short);

void helpScreen();

/*LEADERBOARD PROTOYPES*/

void lBHndlr(short = 0, string = "Dummy");

void lBRead(vector<short> &, vector<string> &);
void lBGen();

bool isNHi(short, vector<short>);
void lBWrite(short, string);
void lBSort(vector<short> &, vector<string> &);
void lBDsply(vector<short>, vector<string>);

int main()
{

    mainMenu();

    return 0;
}

void mainMenu()
{

    short choice{};

    do
    {
        cout << "8==========================================================8" << '\n'
             << "|                                                          |" << '\n'
             << "|                      CRAZY EIGHTS                        |" << '\n'
             << "| Please input a single integer for your menu selection... |" << '\n'
             << "8==========================================================8" << '\n';

        cout << "8==========================================================8" << '\n'
             << "|                                                          |" << '\n'
             << "| 1.) Play Game                                            |" << '\n'
             << "| 2.) Leaderboard                                          |" << '\n'
             << "| 3.) Help                                                 |" << '\n'
             << "| 0.) Exit                                                 |" << '\n'
             << "|                                                          |" << '\n'
             << "8==========================================================8" << '\n';

        cin >> choice;

        if (choice == 1)
            gameHandler();
        if (choice == 2)
            lBHndlr();
        if (choice == 3)
            helpScreen();
        if (choice == 0)
        {
            cout << '\n'
                 << "Buh Bye!" << '\n';
            exit(0);
        }

    } while (choice != 0);

    return;
}

void gameHandler()
{

    const short TTLDECK{52};

    short rndCnt{0},
        indx{}, // indx to be used EXCLUSIVELY for keeping track of remaining cards in deck
        p1TotS{0},
        p2TotS{0},
        rndRslt{};

    string plyr1Nm{},
        plyr2Nm{},
        deck[TTLDECK],
        pile[TTLDECK];

    vector<string> p1Hnd;
    vector<string> p2Hnd;

    bool crzySvn{false},
        gameOvr{false};

    plyrSetup(plyr1Nm, plyr2Nm); // request user-input player names, calls clearScreen function

    do
    {
        if (rndCnt > 0)
            indx = 0;

        deckSetup(deck, TTLDECK); // create & shuffle 52 deck of playing cards, calls shuffle function

        roundSetup(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn); // distribute two hands of seven cards and the first card of the pile

        rndRslt = gameMenu(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn, plyr1Nm, plyr2Nm); // interactive game-loop, handles player turns, calls drawAction, playAction, viewPile, viewHand, roundCheck, & clearScreen functions

        ++rndCnt;

    } while (!scoreCount(p1Hnd, p2Hnd, p1TotS, p2TotS, rndRslt, plyr1Nm, plyr2Nm, rndCnt, crzySvn)); // function which calculates and displays current score if either player score meets or exceeds the required # of points return true & break the loop

    resultMenu(p1TotS, p2TotS, plyr1Nm, plyr2Nm, rndCnt); // displays winner, number of points between both players, and the amount of rounds taken to win the game, brings up menu to either quit program or call mainMenu function
                                                          // regardless of choice resets all relevant information for the next game.

    return;
}

void plyrSetup(string &plyr1Nm, string &plyr2Nm)
{

    cout << "Please Input a Name for Player 1:" << '\n';
    cin >> plyr1Nm;

    cout << "Please Input a Name for Player 2:" << '\n';
    cin >> plyr2Nm;

    return;
}

void deckSetup(string deck[], short TTLDECK)
{

    char rank[]{"A23456789TJQK"},
        suit[]{"SDCH"};

    string crdFill{"  "},
        fileNm{"deck52.txt"},
        cardIn{};

    fstream fileOut,
        fileIn;

    fileOut.open(fileNm, ios::out);

    for (unsigned char card = 0; card < TTLDECK; card++)
    {
        crdFill[0] = rank[card % 13];
        crdFill[1] = suit[card / 13];
        fileOut << crdFill << '\n';
    }

    // 52-deck printed to file, now closing file

    fileOut.close();

    fileIn.open(fileNm.c_str(), ios::in);

    for (unsigned char count = 0; count < TTLDECK; count++)
    {
        fileIn >> cardIn;
        deck[count] = cardIn;
    }

    // 52-deck printed to array, now closing file again

    fileIn.close();

    cout << "UNSHUFFLED DECK" << '\n';

    for (unsigned char count = 0; count < TTLDECK; count++)
    {
        cout << setw(3) << deck[count];

        if ((1 + count) % 13 == 0)
            cout << '\n';
    }

    shuffle(deck, TTLDECK);

    cout << "SHUFFLED DECK" << '\n';

    for (unsigned char count = 0; count < TTLDECK; count++)
    {
        cout << setw(3) << deck[count];

        if ((1 + count) % 13 == 0)
            cout << '\n';
    }

    return;
}

void shuffle(string deck[], short TTLDECK)
{

    srand(static_cast<unsigned int>(time(0))); // sets a random value seed based off of the current time

    int rndCrd1{};
    int rndCrd2{};
    string temp{};

    for (int i{}; i < 500; i++)
    {
        rndCrd1 = rand() % TTLDECK;
        rndCrd2 = rand() % TTLDECK;

        temp = deck[rndCrd1];
        deck[rndCrd1] = deck[rndCrd2];
        deck[rndCrd2] = temp;
    }

    return;
}

void roundSetup(string deck[], short TTLDECK, vector<string> &p1Hnd, vector<string> &p2Hnd, string pile[], short &indx, bool &crzySvn)
{
    // assigns a card string to an element in the p*Hnd vector from the deck based off index,
    // incrementing index immediately after a card is assigned

    for (unsigned char count{0}; count < 7; count++)
    {
        p1Hnd.push_back(deck[indx]);
        ++indx;
        p2Hnd.push_back(deck[indx]);
        ++indx;
    }

    cout << "PLAYER 1's HAND DISPLAY" << '\n';

    for (unsigned char count{}; count < 7; count++)
    {
        cout << p1Hnd[count] << " ";
    }

    cout << '\n';

    cout << "PLAYER 2's HAND DISPLAY" << '\n';

    for (unsigned char count{}; count < 7; count++)
    {
        cout << p2Hnd[count] << " ";
    }

    cout << '\n';

    // begin the pile with a single card

    pile[0] = deck[indx];
    ++indx;

    cout << "BEGINNING CARD" << '\n';

    cout << pile[0] << '\n';

    if (pile[0][0] == '8')
        crzySvn = true;

    cout << "CRAZY STATUS" << '\n';
    if (crzySvn == false)
        cout << "8\'s" << '\n';
    if (crzySvn == true)
        cout << "7\'s" << '\n';

    return;
}

short gameMenu(string deck[], short TTLDECK, vector<string> &p1Hnd, vector<string> &p2Hnd, string pile[], short &indx, bool crzySvn, string plyr1Nm, string plyr2Nm)
{

    // you should probably utilize clearScreen() output related to an action is displayed but for debugging purposes hold-off for now

    unsigned char plyrTrn{'1'};

    char crzyRnk{crzySvn ? '7' : '8'};

    short choice{},
        plIndx{},
        rndRslt{};

    bool playMde{false};

    bool p1Pass = false,
         p2Pass = false,
         passEnd = false;

    clearScreen();

    while (!p1Hnd.empty() && !p2Hnd.empty() > 0 && passEnd == false) // WE HAVE TO COME UP WITH SOME SORT OF TEST FOR BREAKING THE LOOP, SHOULD TEST FOR AN EMPTY HAND OR TWO PASSES FROM BOTH PLAYERS USE && OR ONE BIG FUNCTION
    {

        if (plyrTrn == '1')
        {

            p1Pass = false;

            do
            {
                cout << "It is " << plyr1Nm << "'s turn! Please input a single integer for your selection." << '\n'
                     << '\n';
                cout << "1.) Draw Card" << '\n'
                     << "2.) Play Card" << '\n'
                     << "3.) View Pile" << '\n'
                     << "4.) View Hand" << '\n'
                     << "0.) Pass" << '\n'
                     << '\n';

                cin >> choice;

                switch (choice)
                {
                case 1:
                    drawAction(deck, TTLDECK, p1Hnd, indx);
                    break;
                case 2:
                    playAction(pile, plIndx, p1Hnd, crzyRnk, playMde, TTLDECK);
                    break;
                case 3:
                    viewPile(pile, TTLDECK, plIndx);
                    break;
                case 4:
                    viewHand(p1Hnd);
                    break;
                case 0:
                    if (canPass(pile, plIndx, indx, p1Hnd, crzyRnk))
                    {
                        playMde = true;
                        p1Pass = true;
                    }
                    else
                    {
                        cout << '\n'
                             << "You cannot pass your turn! You either have playable cards in your hand or there are cards still left in the deck." << '\n'
                             << '\n';
                    }
                    break;
                }
            } while (!playMde);

            plyrTrn = '2';
            playMde = false;
            clearScreen();
        }

        else if (plyrTrn == '2')
        {

            p2Pass = false;

            do
            {
                cout << "It is " << plyr2Nm << "'s turn! Please input a single integer for your selection." << '\n'
                     << '\n';
                cout << "1.) Draw Card" << '\n'
                     << "2.) Play Card" << '\n'
                     << "3.) View Pile" << '\n'
                     << "4.) View Hand" << '\n'
                     << "0.) Pass" << '\n'
                     << '\n';

                cin >> choice;

                switch (choice)
                {
                case 1:
                    drawAction(deck, TTLDECK, p2Hnd, indx);
                    break;
                case 2:
                    playAction(pile, plIndx, p2Hnd, crzyRnk, playMde, TTLDECK);
                    break;
                case 3:
                    viewPile(pile, TTLDECK, plIndx);
                    break;
                case 4:
                    viewHand(p2Hnd);
                    break;
                case 0:
                    if (canPass(pile, plIndx, indx, p2Hnd, crzyRnk))
                    {
                        playMde = true;
                        p2Pass = true;
                    }
                    else
                    {
                        cout << '\n'
                             << "You cannot pass your turn! You either have playable cards in your hand or there are cards still left in the deck." << '\n'
                             << '\n';
                    }
                }
            } while (!playMde);

            plyrTrn = '1';
            playMde = false;

            clearScreen();
        }

        if (p1Pass == true && p2Pass == true)
        {
            passEnd = true;
            cout << "PASS END TRUE" << '\n';
        }
        else
        {
            cout << "PASS END FAIL" << '\n';
        }
    }

    if (p1Hnd.size() == 0)
    {
        rndRslt = 1;
    }
    else if (p2Hnd.size() == 0)
    {
        rndRslt = 2;
    }
    else if (passEnd == true)
    {
        rndRslt = 3;
    }

    plIndx = 0;

    return rndRslt;
}

void drawAction(string deck[], short TTLDECK, vector<string> &plyrHnd, short &indx)
{

    if (indx != TTLDECK - 1)
    {
        plyrHnd.push_back(deck[indx]);

        cout << "You've drawn the " << deck[indx] << '.' << '\n';

        ++indx;

        cout << "There are " << (TTLDECK - 1) - indx << " cards remaining..." << '\n'
             << '\n';
    }
    else
    {
        cout << "The deck has been exhausted! Either play a card from your hand or pass." << '\n'
             << '\n';
    }

    return;
}

void playAction(string pile[], short &plIndx, vector<string> &plyrHnd, char crzyRnk, bool &playMde, short TTLDECK)
{

    int choice{};

    short cont{1}; // stores input for confirmation of passing into the next turn

    string temp{};

    viewHand(plyrHnd);

    viewPile(pile, TTLDECK, plIndx);

    cout << "Please play your desired card by inputting the corresponding integer, input a negative integer to exit this screen." << '\n'
         << '\n';

    do
    {
        do
        {

            cin >> choice;

            if (choice < 0)
                return;

            if (choice > plyrHnd.size() - 1)
            {
                cout << "Invalid input, please input an integer which is displayed to the far-left." << '\n';
            }

        } while (choice > plyrHnd.size() - 1);

        if (!isCompat(pile, plIndx, plyrHnd, crzyRnk, choice))
        {
            cout << "The selected card cannot be played! It must either have matching suit, rank, or be an eight." << '\n'
                 << '\n';
        }

    } while (!isCompat(pile, plIndx, plyrHnd, crzyRnk, choice));

    if (isCompat(pile, plIndx, plyrHnd, crzyRnk, choice) == true)
    {

        cout << "You play the card " << plyrHnd[choice] << "." << '\n';

        ++plIndx;
        pile[plIndx] = plyrHnd[choice];

        if (plyrHnd[choice][0] == crzyRnk)
        {
            suitChange(pile, plIndx);
        }

        temp = plyrHnd[plyrHnd.size() - 1];
        plyrHnd[plyrHnd.size() - 1] = plyrHnd[choice];
        plyrHnd[choice] = temp;

        plyrHnd.pop_back();

        playMde = true;
    }

    cout << "You've made your play, please input 0 to pass to the next turn." << '\n';

    while (cont != 0)
    {
        cin >> cont;
    }
    return;
}

bool isCompat(string pile[], short plIndx, vector<string> plyrHnd, char crzyRnk, int choice)
{

    char compatR{pile[plIndx][0]},
        compatS{pile[plIndx][1]};

    if (compatR == plyrHnd[choice][0] || compatS == plyrHnd[choice][1] || crzyRnk == plyrHnd[choice][0])
        return true;
    else
        return false;

    return false; // default to return false
}

void suitChange(string pile[], short plIndx)
{

    short choice{};

    string suitOut{};

    cout << '\n'
         << "You've played a wildcard! Please make your selection of which suit you would like to change the current card to by inputting the corresponding integer." << '\n';
    cout << "1.) Spades" << '\n'
         << "2.) Diamonds" << '\n'
         << "3.) Clubs" << '\n'
         << "4.) Hearts" << '\n';

    do
    {
        cin >> choice;
    } while (choice <= 0 && choice > 4);

    switch (choice)
    {
    case 1:
        pile[plIndx][1] = 'S';
        suitOut = "Spades";
        break;
    case 2:
        pile[plIndx][1] = 'D';
        suitOut = "Diamonds";
        break;
    case 3:
        pile[plIndx][1] = 'C';
        suitOut = "Clubs";
        break;
    case 4:
        pile[plIndx][1] = 'H';
        suitOut = "Hearts";
        break;
    }

    cout << "You've changed the top card's suit to " << suitOut << '.' << '\n';

    return;
}

void viewPile(string pile[], short TTLDECK, short plIndx)
{

    cout << "The current card top card of the discard pile is: " << pile[plIndx] << '\n'
         << '\n';

    return;
}

void viewHand(vector<string> plyrHnd)
{

    cout << "You currently hold the following " << plyrHnd.size() << " cards in your hand:" << '\n';

    for (int count = 0; count < plyrHnd.size(); count++)
    {
        cout << count << ".) " << plyrHnd[count] << '\n';
    }

    cout << '\n';
    cout << '\n'
         << "Input the integers displayed to the far-left when playing a card." << '\n'
         << '\n';

    return;
}

bool canPass(string pile[], short plIndx, short indx, vector<string> plyrHnd, char crzyRnk)
{

    char testR{pile[plIndx][0]},
        testS{pile[plIndx][1]};

    short cont{1};

    if (indx != 51) // 51 representing TTLDECK-1
    {
        cout << "DECKFAIL" << '\n'; // debug outputs REMOVE IN FINAL VERSION
        return false;
    }

    for (short count = 0; count < plyrHnd.size(); count++)
    {
        if (plyrHnd[count][0] == testR)
        {
            cout << "RANKFAIL" << '\n';
            return false;
        }
        if (plyrHnd[count][1] == testS)
        {
            cout << "SUITFAIL " << testS << ' ' << count << '\n';
            return false;
        }
        if (plyrHnd[count][0] == crzyRnk)
        {
            cout << "CRAZYFAIL" << '\n';
            return false;
        }
    }

    cout << '\n'
         << "You pass your turn to the next player, please input 0 to continue" << '\n';

    while (cont != 0)
    {
        cin >> cont;
    }

    return true;
}

bool scoreCount(vector<string> &p1Hnd, vector<string> &p2Hnd, short &p1TotS, short &p2TotS, short rndRslt, string plyr1Nm, string plyr2Nm, short rndCnt, bool crzySvn)
{

    short p1RndS = 0,
          p2RndS = 0,
          cont = 1;

    clearScreen();

    if (rndRslt == 1)
    {
        p1TotS += cardCalc(p2Hnd, crzySvn);

        cout << '\n'
             << plyr1Nm << " has won the round! Transferring the value of "
             << plyr2Nm << "\'s hand to " << plyr1Nm << "\'s score!" << '\n'
             << '\n';
    }
    if (rndRslt == 2)
    {
        p2TotS += cardCalc(p1Hnd, crzySvn);

        cout << '\n'
             << plyr2Nm << " has won the round! Transferring the value of "
             << plyr1Nm << "\'s hand to " << plyr2Nm << "\'s score!" << '\n'
             << '\n';
    }
    if (rndRslt == 3)
    {
        p1RndS = cardCalc(p1Hnd, crzySvn);
        p2RndS = cardCalc(p2Hnd, crzySvn);

        if (p1RndS < p2RndS)
        {
            p1TotS += fdim(p2RndS, p1RndS);

            cout << '\n'
                 << "The deck has been exhausted... " << plyr1Nm << " wins be default due to "
                 << "having the lowest value hand!" << '\n'
                 << "Transferring the difference to " << plyr1Nm
                 << "\'s score!" << '\n'
                 << '\n';
        }
        if (p1RndS > p2RndS)
        {
            p2TotS += fdim(p1RndS, p2RndS);

            cout << '\n'
                 << "The deck has been exhausted... " << plyr2Nm << " wins be default due to "
                 << "having the lowest value hand!" << '\n'
                 << "Transferring the difference to " << plyr2Nm
                 << "\'s score!" << '\n'
                 << '\n';
        }
        if (p1RndS == p2RndS)
        {
            cout << "The deck has been exhausted... Both players share the same value hand!"
                 << '\n'
                 << " This round was a complete waste of everybodys time!" << '\n'
                 << '\n';
        }
    }

    if (p1TotS < 100 && p2TotS < 100)
    {

        cout << "ROUND " << rndCnt << " RESULTS:" << '\n'
             << '\n';

        cout << plyr1Nm << "\'s Total Score:" << setw(4) << p1TotS << '\n';
        cout << plyr2Nm << "\'s Total Score:" << setw(4) << p2TotS << '\n'
             << '\n';

        cout << "Please Input 0 to continue to the next round..." << '\n';

        while (cont != 0)
        {
            cin >> cont;
        }

        p1Hnd.clear();
        p2Hnd.clear();

        return false;
    }

    p1Hnd.clear();
    p2Hnd.clear();

    return true;
}

short cardCalc(vector<string> plyrHnd, bool crzySvn)
{

    short plyrTot = 0;

    for (short count = 0; count < plyrHnd.size(); count++)
    {

        switch (plyrHnd[count][0])
        {
        case 'A':
            plyrTot += 1;
            cout << "READ ACE" << '\n';
            break;
        case '2':
            plyrTot += 2;
            cout << "READ TWO" << '\n';
            break;
        case '3':
            plyrTot += 3;
            cout << "READ THREE" << '\n';
            break;
        case '4':
            plyrTot += 4;
            cout << "READ FOUR" << '\n';
            break;
        case '5':
            plyrTot += 5;
            cout << "READ FIVE" << '\n';
            break;
        case '6':
            plyrTot += 6;
            cout << "READ SIX" << '\n';
            break;
        case '7':
            crzySvn ? plyrTot += 50 : plyrTot += 7;
            cout << "READ SEVEN" << '\n';
            break;
        case '8':
            crzySvn ? plyrTot += 8 : plyrTot += 50;
            cout << "READ EIGHT" << '\n';
            break;
        case '9':
            plyrTot += 9;
            cout << "READ NINE" << '\n';
            break;
        case 'T':
        case 'J':
        case 'Q':
        case 'K':
            plyrTot += 10;
            cout << "READ A COURT CARD OR TEN" << '\n';
            break;
        }
    }

    cout << "plyrTOT: " << plyrTot << '\n';

    return plyrTot;
}

void clearScreen()
{

    for (int count{0}; count < 75; count++)
        cout << '\n';

    return;
}

void resultMenu(short p1TotS, short p2TotS, string plyr1Nm, string plyr2Nm, short rndCnt)
{

    short choice{3};

    clearScreen();

    if (p1TotS > p2TotS)
    {
        cout << "After " << rndCnt << " rounds played " << plyr1Nm << " has won the"
             << " game with a total of: " << p1TotS << " points!" << '\n'
             << '\n';
    }
    else if (p1TotS < p2TotS)
    {
        cout << "After " << rndCnt << " rounds played " << plyr2Nm << " has won the"
             << " game with a total of: " << p2TotS << " points!" << '\n'
             << '\n';
    }

    cout << "FINAL RESULTS:" << '\n'
         << '\n';

    cout << plyr1Nm << "\'s Total Score:" << setw(4) << p1TotS << '\n';
    cout << plyr2Nm << "\'s Total Score:" << setw(4) << p2TotS << '\n'
         << '\n';

    if (p1TotS > p2TotS)
    {
        lBHndlr(p1TotS, plyr1Nm);
    }
    else if (p1TotS < p2TotS)
    {
        lBHndlr(p2TotS, plyr2Nm);
    }

    cout << "8==============================================================================8" << '\n';
    cout << "| This game has ended, please input any of the integers displayed to continue. |" << '\n';
    cout << "|                                                                              |" << '\n';
    cout << "| 1.) Play Again                                                               |" << '\n';
    cout << "| 2.) Quit to Main Menu                                                        |" << '\n';
    cout << "| 0.) Quit Game                                                                |" << '\n';
    cout << "8==============================================================================8" << '\n';

    do
    {
        cin >> choice;
    } while (choice != 1 && choice != 2 && choice != 0);

    switch (choice)
    {
    case 1:
        gameHandler();
        break;
    case 2:
        mainMenu();
        break;
    case 0:
        exit(0);
        break;
    }

    return;
}

void helpScreen()
{

    string fileNm{"help.txt"};

    string display;

    ifstream fileIn;

    fileIn.open("help.txt");

    if (fileIn)
    {

        getline(fileIn, display);

        while (fileIn)
        {
            cout << display << '\n';

            getline(fileIn, display);
        }

        fileIn.close();

        cout << '\n';
    }
    else
    {
        cout << "Error: " << fileNm << " not found." << '\n';
    }
    return;
}

void lBHndlr(short plyrScr, string plyrNm)
{

    short choice{2};

    vector<short> lBScore;
    vector<string> lBNames;

    // call lBRead passing the vectors to hold player scores & names filled with the information from the file
    // function should read and copy the text representing the score in one value and the player's name in another
    // thus the vector containing the score and the vector containing the name are parallel

    lBRead(lBScore, lBNames);

    // call boolean function isNHi which runs through the length of the vector lBScore and returns true if the
    // input plyrScore value is larger than any of the values within the array

    // if true run the function lBwrite which writes the values of plyrScr & plyrNm (IN THAT ORDER) to the
    // end of the file. Run lBRead again to update the values of the vectors to include the new score & name.

    if (isNHi(plyrScr, lBScore))
    {

        cout << "You've Achieved a new high-score! Would you like to be recorded on the leaderboards?" << '\n';
        cout << "1.) Yes!" << '\n'
             << "0.) NO!" << '\n'
             << '\n';

        do
        {
            cin >> choice;
        } while (choice != 1 && choice != 0);

        if (choice == 1)
        {
            lBWrite(plyrScr, plyrNm);
            lBRead(lBScore, lBNames);
        }
        if (choice == 2)
            return;
    }

    // run a selection sort which sorts the values of vector lBScore, it should also sort
    // the vector lBNames at the same positions (they're parallel)

    lBSort(lBScore, lBNames);

    // display the now sorted vectors

    lBDsply(lBScore, lBNames);

    return;
}

void lBRead(vector<short> &lBScore, vector<string> &lBNames) // reads in the values stored in a file and inputs them into a vector
{

    ifstream fileIn;

    string fileNm{"plyrScores.txt"}; // file should be organized as (player score *space* player name)

    fileIn.open("plyrScores.txt");

    short sVar{};
    string nVar{};

    if (!fileIn) // test whether file can be retrieved, if not, generate a new one calling lBGen
    {

        fileIn.close();

        cout << "Failed to return leaderboard file: " << fileNm << '\n';
        cout << "Generating a default file..." << '\n'
             << '\n';

        lBGen();

        fileIn.open("plyrScores.txt");
    }

    if (!lBScore.empty() || !lBNames.empty()) // if either vector still has values stored within it, clear it before getting fresh data
    {
        lBNames.clear();
        lBScore.clear();
    }

    while (fileIn)
    {

        fileIn >> sVar;
        fileIn >> nVar;
        lBScore.push_back(sVar);
        lBNames.push_back(nVar);

        cout << "I'M RUNNING" << '\n'; // test display REMOVE IN FINAL VERSION
    }

    for (short count{0}; count < lBNames.size() - 1; count++)
    {
        cout << lBNames[count] << '\n';
        cout << lBScore[count] << '\n'
             << '\n';
    }

    fileIn.close();

    return;
}

bool isNHi(short plyrScr, vector<short> lBScore)
{
    for (short count{0}; count < lBScore.size(); count++)
    {
        if (plyrScr >= lBScore[count])
            return true;

        else
            return false;
    }

    return false; // default to return false
}

void lBWrite(short plyrScr, string plyrNm) // appends the score & name (IN THAT ORDER) to the file plyrScrs.txt
{

    fstream outFile;

    outFile.open("plyrScores.txt", ios::app);

    outFile << '\n'
            << plyrScr << ' ' << plyrNm;

    outFile.close();

    return;
}

void lBSort(vector<short> &lBScore, vector<string> &lBNames)
{

    short strtScn{0},
        minIndx{0},
        minScr{0};

    string minNm{};

    for (strtScn = 0; strtScn < lBScore.size() - 1; strtScn++)
    {

        minIndx = strtScn;
        minScr = lBScore[strtScn];
        minNm = lBNames[strtScn];

        for (short indx = strtScn + 1; indx < lBScore.size() - 1; indx++)
        {
            if (lBScore[indx] < minScr)
            {
                minScr = lBScore[indx];
                minNm = lBNames[indx];
                minIndx = indx;
            }
        }
        lBScore[minIndx] = lBScore[strtScn];
        lBScore[strtScn] = minScr;
        lBNames[minIndx] = lBNames[strtScn];
        lBNames[strtScn] = minNm;
    }

    cout << "SORTED" << '\n'
         << '\n';

    for (short count{0}; count < lBScore.size() - 1; count++)
    {
        cout << lBNames[count] << '\n';
        cout << lBScore[count] << '\n'
             << '\n';
    }

    return;
}

void lBDsply(vector<short> lBScore, vector<string> lBNames)
{

    short choice{1};

    cout << "8==============8" << '\n';
    cout << "| HIGH  SCORES |" << '\n';
    cout << "8==============8" << '\n';

    // due to arrays being sorted from lowest-to-highest display results in reverse

    for (short count = {lBScore.size() - 2}, rCount{1}; count != -1; --count, ++rCount)
    {
        cout << setw(2) << rCount << ".)" << ' ' << lBNames[count] << setw(6) << lBScore[count]
             << '\n'
             << '\n';
    }

    cout << "Please input 0 to exit this screen" << '\n';

    while (choice != 0)
        cin >> choice;

    return;
}

void lBGen()
{

    ofstream outFile;

    string fileNm{"plyrScores.txt"};

    outFile.open("plyrScores.txt");

    outFile << 100 << ' ' << "Mona";

    outFile.close();

    cout << "Generated default leaderboard file: " << fileNm << '\n'
         << '\n';

    return;
}