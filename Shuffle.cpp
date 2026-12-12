/***
* Andrew Byi
* abyi
* 2024 Winter CSE101 PA5
* Shuffle.cpp
* Uses functions from List.h to shuffle a list of numbers
***/ 

#include "List.h"

using namespace std;

void shuffle(List& D);

int main(int argc, char* argv[])
{
    int input;
    List deck;
    List shuff;
    // check command line for correct number of arguments
    
    if( argc != 2 ){
        cerr << "Usage: " << argv[0] << " <integer>" << endl;
        return(EXIT_FAILURE);
    }
    // makes sure the input is an integer
    try
    {
        input = stoi(argv[1]);
    }
    catch(const std::exception& e)
    {
        cerr << "invalid input" << '\n';
        return(EXIT_FAILURE);
    }
    cout << "deck size       shuffle count" << endl;
    cout << "------------------------------" << endl;
    for(int i = 1; i <= input; i++)
    {
        int c;
        deck.insertBefore(ListElement(i));
        shuff.insertBefore(ListElement(i));
        for(c = 1; c <= i; c++)
        {
            shuffle(shuff);
            if(deck == shuff)
            {
                break;
            }
        }
        if(i < 10)
        {
            cout << " " << i << "               " << c << endl;
        }
        else if(i < 100)
        {
            cout << " " << i << "              " << c << endl;
        }
        else
        {
            cout << " " << i << "             " << c << endl;
        }
        shuff.moveBack();
    }
    return 0;
}

void shuffle(List& D)
{
    int n = D.length();
    int splitInd;
    if((n % 2) == 0)
    {
        splitInd = n/2;
    }
    else if(n == 1)
    {
        return;
    }
    else
    {
        splitInd = (n-1)/2;
    }
    while(splitInd != D.length())
    {
        D.moveFront();
        
        while (D.position() <= splitInd)
        {
            D.moveNext();
        }
        D.insertBefore(D.front());
        D.moveFront();
        D.eraseAfter();
        splitInd++;
    }
}