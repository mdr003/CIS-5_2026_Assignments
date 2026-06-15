/*
  File: crazyeightsgame_v3.cpp
  Author: Mona Ramirez
  Date: 06/02/26
  Purpose: Program which generates a 52-deck of playing cards, and writes them
          to a file. The program then reads the file and assigns each face to a
	  cell in a single-dimensional array representing the deck itself.

	   Program then proceeds to shuffle the elements of the array to
	  simulate the shuffling of the deck.
*/ 

#include<iostream>
#include<fstream>
#include<string>
#include<iomanip>
#include<cstdlib>
#include<vector>
using namespace std;

void menu(); //main menu function, reminder to rename to mainMenu for the sake of clarity
void deckSetup(); //writes & prints cards to file then assigns the cards to an array calls the shuffle function
void gameSetup(string[],int); //assigns "cards" to two vectors representing starting player hands, assigns a single card to the pile and checks if it's an eight. should contain data subject to change each round
void shuffle(string[],int); //randomly shuffles the values within the deck element 
void drawAction(string[],int); 
//void gameMenu();
void plyrSetup(string &,string &); //asks for and assigns user-input names
void gameHandler(string[],int,vector<string>,vector<string>,string[],short &,bool); //should contain data that should not change each round.
  
int main()
{

  menu();
  
  return 0;
  
}

void menu()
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
	 << "| 1.) DRAW CARDS |" << '\n'
	 << "| 0.) EXIT       |" << '\n'
	 << "|                |" << '\n'
	 << "8================8" << '\n';

    cin >> choice;

    if(choice==1)
    deckSetup();
    if(choice==0)
    {
      cout << "Buh Bye!" << '\n';
      exit(0);
    }
  }
  while(choice!=0);

  return;
  
}

void deckSetup()
{

  const short TTLDECK{52};

  char rank[]{"A23456789TJQK"},
       suit[]{"SDCH"};

  string crdFill{"  "},
         fileNm{"deck52.txt"},
         cardIn{},
         deck[TTLDECK];

  fstream fileOut,
          fileIn;

  fileOut.open(fileNm, ios::out);

  for(unsigned char card=0;card<TTLDECK;card++)
  {
    crdFill[0]=rank[card%13];
    crdFill[1]=suit[card/13];
    fileOut << crdFill << '\n';
  }

  //52-deck printed to file, now closing file

  fileOut.close();

  fileIn.open(fileNm.c_str(), ios::in);

  for(unsigned char count=0;count<TTLDECK;count++)
  {
    fileIn >> cardIn;
    deck[count]=cardIn;
  }

  //52-deck printed to array, now closing file again
  
  fileIn.close();

  cout << "UNSHUFFLED DECK" << '\n';

  for(unsigned char count=0;count<TTLDECK;count++)
  {
    cout << setw(3) << deck[count];
    
    if((1+count)%13==0)
    cout << '\n';
  }

  shuffle(deck,TTLDECK);

  cout << "SHUFFLED DECK" << '\n';

  for(unsigned char count=0;count<TTLDECK;count++)
  {
    cout << setw(3) << deck[count];
    
    if((1+count)%13==0)
    cout << '\n';
  }

  gameSetup(deck,TTLDECK);
  
  return;
  
}

void shuffle(string deck[], int TTLDECK)
{

  srand(static_cast<unsigned int>(time(0)));  //sets a random value seed based off of the current time

  int rndCrd1{};
  int rndCrd2{};
  string temp{};
  
  for(int i{}; i<500;i++)
  {
    rndCrd1 = rand() % TTLDECK;
    rndCrd2 = rand() % TTLDECK;

    temp = deck[rndCrd1];
    deck[rndCrd1] = deck[rndCrd2];
    deck[rndCrd2] = temp;
  }

  return;

}

void gameSetup(string deck[], int TTLDECK)
{

  vector<string> p1Hnd(7);
  vector<string> p2Hnd(7);
  string pile[TTLDECK];
  
  short indx{0};

  bool crzySvn{false};

  //assigns a card string to an element in the p*Hnd vector from the deck based off index,
  //incrementing index immediately after a card is assigned
  
  for(unsigned char count{};count<7;count++)
  {
    p1Hnd[count]=deck[indx];
    ++indx;
    p2Hnd[count]=deck[indx];
    ++indx;
  }
  
  cout << "PLAYER 1's HAND DISPLAY" << '\n';
  
  for(unsigned char count{};count<7;count++)
  {
    cout << p1Hnd[count] << " ";
  }

  cout << '\n';

  cout << "PLAYER 2's HAND DISPLAY" << '\n';

  for(unsigned char count{};count<7;count++)
  {
    cout << p2Hnd[count] << " ";
  }

  cout << '\n';

  //begin the pile with a single card 
  
  pile[0] = deck[indx];

  cout << "BEGINNING CARD" << '\n';

  cout << pile[0] << '\n';

  if(pile[0][0]=='8')
  crzySvn = true;

  cout << "CRAZY STATUS" << '\n';
  if(crzySvn == false)
  cout << "8\'s" << '\n';
  if(crzySvn == true)
  cout << "7\'s" << '\n';

  gameHandler(deck,TTLDECK,p1Hnd,p2Hnd,pile,indx,crzySvn);
  
  return;
  
}

//keep track of rounds, if first round ask for player names, should call a score-keeping function to determine when game has ended

void gameHandler(string deck[],int TTLDECK,vector<string> p1Hnd,vector<string> p2Hnd,string pile[],short &indx,bool crzySvn)
{
  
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


void gameMenu(string deck[], int TTLDECK)
{
/*
  short choice{};
  
  do
  {
    cout << "Please select from the following options." << '\n'
	 << "1.) Draw Card" << '\n'
	 << "2.) Play Card" << '\n'
	 << "3.) View Pile" << '\n'
	 << "4.) View Hand" << '\n'
	 << "0.) Pass" << '\n';
  }
  while(!passCheck||!playCheck);

  playerSwitch()
    */
  return;

}

