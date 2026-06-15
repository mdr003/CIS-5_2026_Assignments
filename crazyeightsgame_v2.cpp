/*
  File: crazyeightsgame_v2.cpp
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

using namespace std;

void shuffle(string[],int);

int main()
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
  
  return 0;
 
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

