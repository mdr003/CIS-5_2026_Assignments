/*

  File: crazyeightsgame_v8
  Author: Mona Ramirez
  Date: 06/13/26
  Purpose: game which is designed to emulate the card game crazy-eights.

           V8 renames almost all functions to standard set by the assignment. Debugging code is removed,
           and comments have been added to improve clarity. Also more liberal use of the cScreen function
           to remove screen clutter.

*/

#include <iostream> //provides cin & cout utilized throughout
#include <fstream>  //provides function for printing & reading 52_deck.txt file as well as leaderboards
#include <string>   //provides strings
#include <iomanip>  //provides setw function
#include <cstdlib>  //provides rand function(s) necessary for card shuffling and exit() function
#include <vector>   //provides vectors and related functions utilized for player hands
#include <cmath>    //provides fdim function

using namespace std;

/*GAME MENU & GAME LOOP PROTOTYPES*/

void mMenu();                                                                                              // main menu function
void gmHndlr();                                                                                            // function which calls all the functions related to the game-loop, and declares almost all the variables related to the game loop
void plrStUp(string &, string &);                                                                          // accepts user-input names for player 1 & player 2
void dckStUp(string[], short);                                                                             // writes & prints cards to file then assigns the cards to an array calls the shuffle function
void shuffle(string[], short);                                                                             // randomly shuffles the values within the deck element
void rndStUp(string[], short, vector<string> &, vector<string> &, string[], short &, bool &);              // assigns "cards" to two vectors representing starting player hands, assigns a single card to the pile and checks if it's an eight. should contain data subject to change each round
short gMenu(string[], short, vector<string> &, vector<string> &, string[], short &, bool, string, string); // function which contains the round loop, breaks upon hand exhaustion or two passes
void drwActn(string[], short, vector<string> &, short &);                                                  // function which tests if the array deck indx == TTLDECK-1 if not, then increment the index by one and add it to the player who called the functions hand
void plyActn(string[], short &, vector<string> &, char, bool &, short);                                    // function which determines if a player chosen card is playable via calling the isCmpt function will also call the suitChg function if the rank of the chosen card is wild
bool isCmpt(string[], short, vector<string>, char, int);
void suitChg(string[], short);                                                                         // function which displays instructions in output and recieves the input to change the top cards suit, processed via switch statement
void vPile(string[], short, short);                                                                    // displays the element within the pile array that plIndx is currently representing
void vHand(vector<string>);                                                                            // displays the vector specified in the function call
bool canPass(string pile[], short plIndx, short indx, vector<string> plyrHnd, char crzyRnk);           // tests both the rank & suit of a player chosen card against the card currently located at plIndx's value
bool sCount(vector<string> &, vector<string> &, short &, short &, short, string, string, short, bool); // boolean function which calls the crdCalc function to determine player score for that round, returns true when a player's total score is >=100
short crdCalc(vector<string>, bool);                                                                   // calculates the value of a player's hand based off of each card's rank
void cScreen();                                                                                        // clears screen of clutter via a for-loop printing newlines
void rMenu(short, short, string, string, short);                                                       // displays the game's winner along with the final score, calls lBHndlr to determine whether winning players score meets or exceeds the values stored in the scoreboard
void hlpScrn();                                                                                        // prints the basic rules of Crazy Eights

/*LEADERBOARD PROTOTYPES*/

void lBHndlr(short = 0, string = "Dummy");      // function which calls all of the functions related to scoreBoard manipulation & display, declares the vectors which store data from plyrScores.txt
void lBRead(vector<short> &, vector<string> &); // fills two vectors with data read from plyrScores.txt, calls lBGen if the .txt file fails to open
void lBGen();                                   // generates a new text file to store player scores & names
bool isNHi(short, vector<short>);               // boolean function which returns true if the score of a winning player meets or exceeds the score values stored within vectors filled by lBRead
void lBWrite(short, string);                    // appends the players score and name to the plyrScores.txt file
void lBSort(vector<short> &, vector<string> &); // sorts the parallel vectors which store player scores and player names
void lBDsply(vector<short>, vector<string>);    // displays sorted parallel vectors as a leaderboard

int main()
{

    mMenu();

    return 0;
}

void mMenu()
{

    short choice{};

    do
    {

        cScreen();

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
            gmHndlr();
        if (choice == 2)
            lBHndlr();
        if (choice == 3)
            hlpScrn();
        if (choice == 0)
        {
            cout << '\n'
                 << "Buh Bye!" << '\n';
            exit(0);
        }

    } while (choice != 0);

    return;
}

void gmHndlr()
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

    plrStUp(plyr1Nm, plyr2Nm); // request user-input player names, calls cScreen function

    do
    {
        if (rndCnt > 0)
            indx = 0; // following any round past the first one reset the index of the deck array before calling dckStUp

        dckStUp(deck, TTLDECK); // create & shuffle 52 deck of playing cards, calls shuffle function

        rndStUp(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn); // distribute two hands of seven cards and the first card of the pile

        rndRslt = gMenu(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn, plyr1Nm, plyr2Nm); // interactive game-loop, handles player turns, calls drwActn, plyActn, vPile, vHand, roundCheck, & cScreen functions

        ++rndCnt;

    } while (!sCount(p1Hnd, p2Hnd, p1TotS, p2TotS, rndRslt, plyr1Nm, plyr2Nm, rndCnt, crzySvn)); // function which calculates and displays current score if either player score meets or exceeds the required # of points return true & break the loop

    rMenu(p1TotS, p2TotS, plyr1Nm, plyr2Nm, rndCnt); // displays winner, number of points between both players, and the amount of rounds taken to win the game, brings up menu to either quit program or call mMenu function

    return;
}

void plrStUp(string &plyr1Nm, string &plyr2Nm)
{

    cout << "Please Input a Name for Player 1:" << '\n';
    cin >> plyr1Nm;

    cout << "Please Input a Name for Player 2:" << '\n';
    cin >> plyr2Nm;

    return;
}

void dckStUp(string deck[], short TTLDECK)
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

    shuffle(deck, TTLDECK);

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

void rndStUp(string deck[], short TTLDECK, vector<string> &p1Hnd, vector<string> &p2Hnd, string pile[], short &indx, bool &crzySvn)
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

    // begin the pile with a single card

    pile[0] = deck[indx];
    ++indx;

    return;
}

short gMenu(string deck[], short TTLDECK, vector<string> &p1Hnd, vector<string> &p2Hnd, string pile[], short &indx, bool crzySvn, string plyr1Nm, string plyr2Nm)
{

    // you should probably utilize cScreen() output related to an action is displayed but for debugging purposes hold-off for now

    unsigned char plyrTrn{'1'};

    char crzyRnk{crzySvn ? '7' : '8'};

    short choice{},
        plIndx{},
        rndRslt{};

    bool playMde{false};

    bool p1Pass = false,
         p2Pass = false,
         passEnd = false;

    cScreen();

    while (!p1Hnd.empty() && !p2Hnd.empty() > 0 && passEnd == false)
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
                    drwActn(deck, TTLDECK, p1Hnd, indx);
                    break;
                case 2:
                    plyActn(pile, plIndx, p1Hnd, crzyRnk, playMde, TTLDECK);
                    break;
                case 3:
                    vPile(pile, TTLDECK, plIndx);
                    break;
                case 4:
                    vHand(p1Hnd);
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
            cScreen();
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
                    drwActn(deck, TTLDECK, p2Hnd, indx);
                    break;
                case 2:
                    plyActn(pile, plIndx, p2Hnd, crzyRnk, playMde, TTLDECK);
                    break;
                case 3:
                    vPile(pile, TTLDECK, plIndx);
                    break;
                case 4:
                    vHand(p2Hnd);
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

            cScreen();
        }

        if (p1Pass == true && p2Pass == true) // if both players are able to pass setting their respective p*Pass variables to true, set passEnd to true & break the while loop
        {
            passEnd = true;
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

void drwActn(string deck[], short TTLDECK, vector<string> &plyrHnd, short &indx)
{

    // the indx is incrementing through the array, however to simulate the removal of cards from a deck
    // we output the total number of card subtracted by indx

    cScreen();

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

void plyActn(string pile[], short &plIndx, vector<string> &plyrHnd, char crzyRnk, bool &playMde, short TTLDECK)
{

    int choice{};

    short cont{1}; // stores input for confirmation of passing into the next turn

    string temp{};

    cScreen();

    // call vHand & vPile functions so player doesn't have to keep swapping back & forth between menus

    vHand(plyrHnd);

    vPile(pile, TTLDECK, plIndx);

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

        } while (choice > plyrHnd.size() - 1); // prevent a card outside the size of a player's hand from being chosen before another function attempts to access the chosen (non-existent) element

        if (!isCmpt(pile, plIndx, plyrHnd, crzyRnk, choice))
        {
            cout << "The selected card cannot be played! It must either have matching suit, rank, or be an eight." << '\n'
                 << '\n';
        }

    } while (!isCmpt(pile, plIndx, plyrHnd, crzyRnk, choice)); // prevent a non-compatable card from being played, continue the loop

    if (isCmpt(pile, plIndx, plyrHnd, crzyRnk, choice) == true)
    {

        cout << "You play the card " << plyrHnd[choice] << "." << '\n';

        ++plIndx;
        pile[plIndx] = plyrHnd[choice];

        if (plyrHnd[choice][0] == crzyRnk) // test if rank matches with the value of the wildcard variable, call suitChg to allow the player to change the suit of the played wild card
        {
            suitChg(pile, plIndx);
        }

        temp = plyrHnd[plyrHnd.size() - 1];
        plyrHnd[plyrHnd.size() - 1] = plyrHnd[choice];
        plyrHnd[choice] = temp;

        plyrHnd.pop_back();

        playMde = true; // assign playMde to true as playing a card counts as your action for a turn, reset to false within the gMenu loop
    }

    cout << "You've made your play, please input 0 to pass to the next turn." << '\n';

    while (cont != 0)
    {
        cin >> cont;
    }
    return;
}

bool isCmpt(string pile[], short plIndx, vector<string> plyrHnd, char crzyRnk, int choice)
{

    char compatR{pile[plIndx][0]},
        compatS{pile[plIndx][1]}; // acquire the values stored in position [0] & [1] of the string variable held in the element at pile[plindx]

    // test whether the rank or suit values at plyrHnd[choice] are equal to the ones within pile[plIndx] or if the rank value of plyrHand[choice] is equal to the value of the wildcard

    if (compatR == plyrHnd[choice][0] || compatS == plyrHnd[choice][1] || crzyRnk == plyrHnd[choice][0])
        return true;
    else
        return false;

    return false; // default to return false
}

void suitChg(string pile[], short plIndx)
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
    } while (choice <= 0 || choice > 4);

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

void vPile(string pile[], short TTLDECK, short plIndx)
{

    cout << "The current card top card of the discard pile is: " << pile[plIndx] << '\n'
         << '\n';

    return;
}

void vHand(vector<string> plyrHnd)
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

    if (indx != 51) // test whether indx has reached the maximum size of the array, return false if not
    {
        return false;
    }

    for (short count = 0; count < plyrHnd.size(); count++)
    {
        if (plyrHnd[count][0] == testR) // test whether hand has a card whose rank matches the top card of the discard pile
        {
            return false;
        }
        if (plyrHnd[count][1] == testS) // test whether hand has a card whose suit matches the top card of the discard pile
        {
            return false;
        }
        if (plyrHnd[count][0] == crzyRnk) // test whether hand has a wildcard, which is playable at any time
        {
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

bool sCount(vector<string> &p1Hnd, vector<string> &p2Hnd, short &p1TotS, short &p2TotS, short rndRslt, string plyr1Nm, string plyr2Nm, short rndCnt, bool crzySvn)
{

    short p1RndS = 0,
          p2RndS = 0,
          cont = 1;

    cScreen();
    
    if (rndRslt == 1)
    {
        p1TotS += crdCalc(p2Hnd, crzySvn);

        cout << '\n'
             << plyr1Nm << " has won the round! Transferring the value of "
             << plyr2Nm << "\'s hand to " << plyr1Nm << "\'s score!" << '\n'
             << '\n';
    }
    if (rndRslt == 2)
    {
        p2TotS += crdCalc(p1Hnd, crzySvn);

        cout << '\n'
             << plyr2Nm << " has won the round! Transferring the value of "
             << plyr1Nm << "\'s hand to " << plyr2Nm << "\'s score!" << '\n'
             << '\n';
    }
    if (rndRslt == 3)
    {
        p1RndS = crdCalc(p1Hnd, crzySvn);
        p2RndS = crdCalc(p2Hnd, crzySvn);

        if (p1RndS < p2RndS)
        {
            p1TotS += fdim(p2RndS, p1RndS); // fdim finds the difference between two variables and returns it as a positive integer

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
        if (p1RndS == p2RndS) // :o)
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

        // clear vectors which store player hands regardless of round outcome in case a player wishes to play again without closing the program

        p1Hnd.clear();
        p2Hnd.clear();

        return false;
    }

    p1Hnd.clear();
    p2Hnd.clear();

    return true;
}

short crdCalc(vector<string> plyrHnd, bool crzySvn)
{

    // run through the entire size of a player's hand testing the rank position of the string value.
    // when the value within that position matches a case, perform an addition assignment operation on the plyrTot
    // variable equal to the point value of the card. Return the entire value of the hand upon completion of the loop

    short plyrTot = 0;

    for (short count = 0; count < plyrHnd.size(); count++)
    {

        switch (plyrHnd[count][0])
        {
        case 'A':
            plyrTot += 1;
            break;
        case '2':
            plyrTot += 2;
            break;
        case '3':
            plyrTot += 3;
            break;
        case '4':
            plyrTot += 4;
            break;
        case '5':
            plyrTot += 5;
            break;
        case '6':
            plyrTot += 6;
            break;
        case '7':
            crzySvn ? plyrTot += 50 : plyrTot += 7;
            break;
        case '8':
            crzySvn ? plyrTot += 8 : plyrTot += 50;
            break;
        case '9':
            plyrTot += 9;
            break;
        case 'T':
        case 'J':
        case 'Q':
        case 'K':
            plyrTot += 10;
            break;
        }
    }

    return plyrTot;
}

void cScreen()
{

    for (int count{0}; count < 75; count++)
        cout << '\n';

    return;
}

void rMenu(short p1TotS, short p2TotS, string plyr1Nm, string plyr2Nm, short rndCnt)
{

    short choice{3};

    cScreen();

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

    // if-else statement determines winner by comparing player scores, passing the data of the
    // higher scoring player to the lBHndlr function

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
        gmHndlr();
        break;
    case 2:
        mMenu();
        break;
    case 0:
        exit(0);
        break;
    }

    return;
}

void hlpScrn()
{

    string fileNm{"help.txt"};

    string display;

    ifstream fileIn;

    short choice{1};

    cScreen();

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

        cout << "Please input 0 to exit this screen" << '\n';

        while (choice != 0)
            cin >> choice;
    }
    else // return error message if file is missing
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

        cout << '\n';
        cout << "You've achieved a new high-score! Would you like to be recorded on the leaderboards?" << '\n';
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

        fileIn.close(); // calling the .close() sub-function as a precaution before generating a new one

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

    // read one variable & one string with each iteration of the while loop
    // values are kept separate from each other by either a blankspace or newline
    // within the file itself

    while (fileIn)
    {

        fileIn >> sVar;
        fileIn >> nVar;
        lBScore.push_back(sVar);
        lBNames.push_back(nVar);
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

void lBWrite(short plyrScr, string plyrNm) // appends the score & name (IN THAT ORDER) to the file plyrScores.txt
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

    return;
}

void lBDsply(vector<short> lBScore, vector<string> lBNames)
{

    short choice{1};

    cScreen();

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
