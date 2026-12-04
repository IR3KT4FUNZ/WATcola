#include "WATCard.h"

#ifdef NOOUTPUT
#define PRINT( stmt )                    // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

WATCard::WATCard() {}

void WATCard::deposit( unsigned int amount ) {
    balance += amount; 
} // deposit

void WATCard::withdraw( unsigned int amount ) {
    balance -= amount; 
} // withdraw

unsigned int WATCard::getBalance() {
    return balance; 
} // getBalance
