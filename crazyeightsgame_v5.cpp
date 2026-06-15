/*

  File: crazyeightsgame_v4
  Author: Mona Ramirez
  Date: 06/11/26
  Purpose: game which is designed to emulate the card game crazy-eights, this current version is testing the use of the
           gameHandler function to control the executions of all the functions related to the game-loop.

           V5 attempts to add a scorecount, difficulty with the complexity of the program forced a refactoring of the code.
           This version functions somewhat, the bugs aren't apparent until gameHandler reaches the scoreCount function, and attempts
           a new round.

*/

#include <iostream> //provides cin & cout utilized throughout
#include <fstream> //provides function for printing & reading 52_deck.txt file
#include <string> //provides strings
#include <iomanip> //provides setw function
#include <cstdlib> //provides rand function(s) necessary for card shuffling
#include <vector> //provides vectors and related functions utilized for player hands
#include <cmath> //provides fdim function

using namespace std;

void mainMenu();                                                                                          // main menu function
void deckSetup(string[], short);                                                                          // writes & prints cards to file then assigns the cards to an array calls the shuffle function
void roundSetup(string[], short, vector<string> &, vector<string> &, string[], short &, bool &);          // assigns "cards" to two vectors representing starting player hands, assigns a single card to the pile and checks if it's an eight. should contain data subject to change each round
void shuffle(string[], short);                                                                            // randomly shuffles the values within the deck element
short gameMenu(string[], short, vector<string>, vector<string>, string[], short &, bool, string, string); // function which contains the round loop, breaks upon hand exhaustion or two passes
void plyrSetup(string &, string &);                                                                       // asks for and assigns user-input names
void gameHandler();                                                                                       // function which calls upon and controls all functions related to game-loop

void drawAction(string[], short, unsigned char, vector<string> &, vector<string> &, short &);               // function which tests if the array deck indx == TTLDECK-1 if not, then increment the index by one and add it to the player who called the functions hand
void playAction(string[], short &, vector<string> &, vector<string> &, unsigned char, char, bool &, short); // function which calls upon isCompat function if true, increment the pile's index (plIndx) by 1 and copy the players chosen card values to the element plIndx, if the cards rank is a wild-card call suitChange function. swap the chosen card with the last card of in the player's hand (vector) and pop the back
void viewPile(string[], short, short);                                                                      // function which determines the top card of the pile from the pile array via the index variable plIndx, displays that card
void viewHand(vector<string>, vector<string>, unsigned char);                                               // function which determines current player from unsigned char, displays their corresponding hand
bool canPass(string[], short, short, vector<string>, vector<string>, unsigned char, char);                  // function which tests the entire size of the players hand for a card which has a matching column to the card at array pile's index (plIndx)

bool isCompat(string[], short, vector<string>, vector<string>, unsigned char, char, int); // tests the two columns of the players chosen card against the two columns of the card at array pile's index (plIndx)
void suitChange(string[], short);                                                         // function which displays instructions in output and recieves the input to change the top cards suit, processed via switch statement

void clearScreen(); // clears screen via a for-loop outputting multiple newlines

bool scoreCount(vector<string>, vector<string>, short &, short &, short, string, string, short);

short cardCalc(vector<string>);

void resultMenu(/*short, short, short, string, string*/);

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

    cout << "8================8" << '\n'
         << "|                |" << '\n'
         << "| 1.) PLAY GAME  |" << '\n'
         << "| 0.) EXIT       |" << '\n'
         << "|                |" << '\n'
         << "8================8" << '\n';

    cin >> choice;

    if (choice == 1)
      gameHandler();
    if (choice == 0)
    {
      cout << "Buh Bye!" << '\n';
      exit(0);
    }
  } while (choice != 0);

  return;
}

void gameHandler()
{

  const short TTLDECK{52};

  short rndCnt{},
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

  bool crzySvn{false};

  plyrSetup(plyr1Nm, plyr2Nm); // request user-input player names, calls clearScreen function

  do
  {
    deckSetup(deck, TTLDECK); // create & shuffle 52 deck of playing cards, calls shuffle function

    roundSetup(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn); // distribute two hands of seven cards and the first card of the pile

    rndRslt = gameMenu(deck, TTLDECK, p1Hnd, p2Hnd, pile, indx, crzySvn, plyr1Nm, plyr2Nm); // interactive game-loop, handles player turns, calls drawAction, playAction, viewPile, viewHand, roundCheck, & clearScreen functions

    ++rndCnt;
  } while (scoreCount(p1Hnd, p2Hnd, p1TotS, p2TotS, rndRslt, plyr1Nm, plyr2Nm, rndCnt) != true); // function which calculates and displays current score if either player score meets or exceeds the required # of points return true & break the loop

  resultMenu(); // displays winner, number of points between both players, and the amount of rounds taken to win the game, brings up menu to either quit program or call mainMenu function
                // regardless of choice resets all relevant information for the next game.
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

  for (unsigned char count{}; count < 7; count++)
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

short gameMenu(string deck[], short TTLDECK, vector<string> p1Hnd, vector<string> p2Hnd, string pile[], short &indx, bool crzySvn, string plyr1Nm, string plyr2Nm)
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

  while (p1Hnd.size() > 0 && p2Hnd.size() > 0 && passEnd == false) // WE HAVE TO COME UP WITH SOME SORT OF TEST FOR BREAKING THE LOOP, SHOULD TEST FOR AN EMPTY HAND OR TWO PASSES FROM BOTH PLAYERS USE && OR ONE BIG FUNCTION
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
          drawAction(deck, TTLDECK, plyrTrn, p1Hnd, p2Hnd, indx);
          break;
        case 2:
          playAction(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, playMde, TTLDECK);
          break;
        case 3:
          viewPile(pile, TTLDECK, plIndx);
          break;
        case 4:
          viewHand(p1Hnd, p2Hnd, plyrTrn);
          break;
        case 0:
          if (canPass(pile, plIndx, indx, p1Hnd, p2Hnd, plyrTrn, crzyRnk))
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
          drawAction(deck, TTLDECK, plyrTrn, p1Hnd, p2Hnd, indx);
          break;
        case 2:
          playAction(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, playMde, TTLDECK);
          break;
        case 3:
          viewPile(pile, TTLDECK, plIndx);
          break;
        case 4:
          viewHand(p1Hnd, p2Hnd, plyrTrn);
          break;
        case 0:
          if (canPass(pile, plIndx, indx, p1Hnd, p2Hnd, plyrTrn, crzyRnk))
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

  plIndx=0;

  return rndRslt;
}

void drawAction(string deck[], short TTLDECK, unsigned char plyrTrn, vector<string> &p1Hnd, vector<string> &p2Hnd, short &indx)
{

  if (indx != TTLDECK - 1)
  {
    if (plyrTrn == '1')
    {
      p1Hnd.push_back(deck[indx]);

      cout << "You've drawn the " << deck[indx] << '.' << '\n';

      ++indx;

      cout << "There are " << TTLDECK-indx << " cards remaining..." << '\n' << '\n';
    }
    else if (plyrTrn == '2')
    {
      p2Hnd.push_back(deck[indx]);

      cout << "You've drawn the " << deck[indx] << '.' << '\n';

      ++indx;

      cout << "There are " << TTLDECK-indx << " cards remaining..." << '\n' << '\n';
    }
  }
  else
  {
    cout << "The deck has been exhausted! Either play a card from your hand or pass." << '\n'
         << '\n';
  }

  return;
}

void playAction(string pile[], short &plIndx, vector<string> &p1Hnd, vector<string> &p2Hnd, unsigned char plyrTrn, char crzyRnk, bool &playMde, short TTLDECK)
{

  int choice{};

  short cont{1}; // stores input for confirmation of passing into the next turn

  string temp{};

  viewHand(p1Hnd, p2Hnd, plyrTrn);

  viewPile(pile, TTLDECK, plIndx);

  cout << "Please play your desired card by inputting the corresponding integer, input a negative integer to exit this screen." << '\n'
       << '\n';

  if (plyrTrn == '1')
  {

    do
    {

      cin >> choice;

      if (choice < 0)
        return;

      if (!isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice))
      {
        cout << "The selected card cannot be played! It must either have matching suit, rank, or be an eight." << '\n'
             << '\n';
      }

    } while (!isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice));

    if (isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice) == true)
    {

      cout << "You play the card " << p1Hnd[choice] << "." << '\n';

      ++plIndx;
      pile[plIndx] = p1Hnd[choice];

      if (p1Hnd[choice][0] == crzyRnk)
      {
        suitChange(pile, plIndx);
      }

      temp = p1Hnd[p1Hnd.size() - 1];
      p1Hnd[p1Hnd.size() - 1] = p1Hnd[choice];
      p1Hnd[choice] = temp;

      p1Hnd.pop_back();

      playMde = true;
    }
  }
  else if (plyrTrn == '2')
  {

    do
    {

      cin >> choice;

      if (choice < 0)
        return;

      if (!isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice))
      {
        cout << "The selected card cannot be played! It must either have matching suit, rank, or be an eight." << '\n'
             << '\n';
      }
    } while (!isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice));

    if (isCompat(pile, plIndx, p1Hnd, p2Hnd, plyrTrn, crzyRnk, choice) == true)
    {

      cout << "You play the card " << p2Hnd[choice] << "." << '\n';

      ++plIndx;
      pile[plIndx] = p2Hnd[choice];

      if (p2Hnd[choice][0] == crzyRnk)
      {
        suitChange(pile, plIndx);
      }

      temp = p2Hnd[p2Hnd.size() - 1];
      p2Hnd[p2Hnd.size() - 1] = p2Hnd[choice];
      p2Hnd[choice] = temp;

      p2Hnd.pop_back();

      playMde = true;
    }
  }

  cout << "Please input 0 to pass to the next turn." << '\n';

  while (cont != 0)
  {
    cin >> cont;
  }
  return;
}

void viewPile(string pile[], short TTLDECK, short plIndx)
{

  cout << "The current card top card of the discard pile is: " << pile[plIndx] << '\n'
       << '\n';

  return;
}

void viewHand(vector<string> p1Hnd, vector<string> p2Hnd, unsigned char plyrTrn)
{

  if (plyrTrn == '1')
  {

    cout << "You currently hold the following " << p1Hnd.size() << " cards in your hand:" << '\n';

    for (int count = 0; count < p1Hnd.size(); count++)
    {
      cout << count << ".) " << p1Hnd[count] << '\n';
    }

    cout << '\n';
    cout << '\n'
         << "Input the integers displayed to the far-left when playing a card." << '\n'
         << '\n';
  }
  else if (plyrTrn == '2')
  {

    cout << "You currently hold the following " << p2Hnd.size() << " cards in your hand:" << '\n';

    for (int count = 0; count < p2Hnd.size(); count++)
    {
      cout << count << ".) " << p2Hnd[count] << '\n';
    }

    cout << '\n';
    cout << '\n'
         << "Input the integers displayed to the far-left when playing a card." << '\n'
         << '\n';
  }

  cout << '\n';

  return;
}

void clearScreen()
{

  for (int count{0}; count < 75; count++)
    cout << '\n';

  return;
}

bool isCompat(string pile[], short plIndx, vector<string> p1Hnd, vector<string> p2Hnd, unsigned char plyrTrn, char crzyRnk, int choice)
{

  char compatR{pile[plIndx][0]},
      compatS{pile[plIndx][1]};

  if (plyrTrn == '1')
  {
    if (compatR == p1Hnd[choice][0] || compatS == p1Hnd[choice][1] || crzyRnk == p1Hnd[choice][0])
      return true;
    else
      return false;
  }
  else if (plyrTrn == '2')
  {
    if (compatR == p2Hnd[choice][0] || compatS == p2Hnd[choice][1] || crzyRnk == p2Hnd[choice][0])
      return true;
    else
      return false;
  }

  return false; // default to return false
}

bool canPass(string pile[], short plIndx, short indx, vector<string> p1Hnd, vector<string> p2Hnd, unsigned char plyrTrn, char crzyRnk)
{

  char testR{pile[plIndx][0]},
      testS{pile[plIndx][1]};

  short cont{1};

  if (indx != 51) // 51 representing TTLDECK-1
  {
    cout << "DECKFAIL" << '\n'; // debug outputs REMOVE IN FINAL VERSION
    return false;
  }

  if (plyrTrn == '1')
  {
    for (short count = 0; count < p1Hnd.size(); count++)
    {
      if (p1Hnd[count][0] == testR)
      {
        cout << "RANKFAIL" << '\n';
        return false;
      }
      if (p1Hnd[count][1] == testS)
      {
        cout << "SUITFAIL " << testS << ' ' << count << '\n';
        return false;
      }
      if (p1Hnd[count][0] == crzyRnk)
      {
        cout << "CRAZYFAIL" << '\n';
        return false;
      }
    }
  }

  if (plyrTrn == '2')
  {

    for (short count = 0; count < p2Hnd.size(); count++)
    {
      if (p2Hnd[count][0] == testR)
      {
        cout << "RANKFAIL" << '\n';
        return false;
      }
      if (p2Hnd[count][1] == testS)
      {
        cout << "SUITFAIL " << testS << ' ' << count << '\n';
        return false;
      }
      if (p2Hnd[count][0] == crzyRnk)
      {
        cout << "CRAZYFAIL" << '\n';
        return false;
      }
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

bool scoreCount(vector<string>p1Hnd, vector<string>p2Hnd, short &p1TotS, short &p2TotS, short rndRslt, string plyr1Nm, string plyr2Nm,short rndCnt)
{

  short p1RndS=0,
        p2RndS=0,
        cont=1;

  clearScreen();

  if(rndRslt==1)
  {
    p1TotS=cardCalc(p2Hnd);

    cout << '\n' << plyr1Nm << " has won the round! Transferring the value of "
         << plyr2Nm << "\'s hand to " << plyr1Nm << "\'s score!" << '\n' << '\n';

  }
  if(rndRslt==2)
  {
    p2TotS=cardCalc(p1Hnd);

    cout << '\n' << plyr2Nm << " has won the round! Transferring the value of "
         << plyr1Nm << "\'s hand to " << plyr2Nm << "\'s score!" << '\n' << '\n';


  }
  if(rndRslt==3)
  {
    p1RndS=cardCalc(p1Hnd);
    p2RndS=cardCalc(p2Hnd);

    if(p1RndS<p2RndS)
    {
      p1TotS+=fdim(p2RndS,p1RndS);

      cout << '\n' << "The deck has been exhausted... " << plyr1Nm << " wins be default due to " 
           << "having the lowest value hand!" << '\n' << "Transferring the difference to " << plyr1Nm
           <<  "\'s score!" << '\n' << '\n';
    }
    if(p1RndS>p2RndS)
    {
      p2TotS+=fdim(p1RndS,p2RndS);

      cout << '\n' << "The deck has been exhausted... " << plyr2Nm << " wins be default due to " 
           << "having the lowest value hand!" << '\n' << "Transferring the difference to " << plyr2Nm
           <<  "\'s score!" << '\n' << '\n';

      
    }
    if(p1RndS==p2RndS)
    {
      cout << "The deck has been exhausted... Both players share the same value hand!"
           << '\n' << " This round was a complete waste of everybodys time!" << '\n' << '\n';
    }
  }

  if(p1TotS<100&&p2TotS<100)
  {

    cout << "ROUND " << rndCnt << " RESULTS:" << '\n' << '\n';

    cout << plyr1Nm << "\'s Total Score:" << setw(4) << p1TotS << '\n';
    cout << plyr2Nm << "\'s Total Score:" << setw(4) << p2TotS << '\n' << '\n';

    cout << "Please Input 0 to continue to the next round..." << '\n';

    while(cont!=0)
    {
      cin >> cont;
    }

    p1Hnd.clear(); //replace with a hand reset function

    p2Hnd.clear();

    return false;
  }
  else
  {

    p1Hnd.clear();

    p2Hnd.clear();

    return true;
  }
}

short cardCalc(vector<string> plyrHnd)
{

  short plyrTot=0;

  for(short count=0;count<plyrHnd.size();count++)
  {

    switch(plyrHnd[count][0])
    {
      case 'A':
      plyrTot+=1;
      break;
      case '2':
      plyrTot+=2;
      break;
      case '3':
      plyrTot+=3;
      break;
      case '4':
      plyrTot+=4;
      break;
      case '5':
      plyrTot+=5;
      break;
      case '6':
      plyrTot+=6;
      break;
      case '7':
      plyrTot+=7;
      break;
      case '8':
      plyrTot+=50;
      break;
      case '9':
      plyrTot+=9;
      break;
      case 'T':
      case 'J':
      case 'Q':
      case 'K':
      plyrTot+=10;
      break;
    }

  }

  cout << "plyrTOT: " << plyrTot << '\n';

  return plyrTot;

}

void resultMenu()
{

  cout << "winrar!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << '\n';

  return;
}
