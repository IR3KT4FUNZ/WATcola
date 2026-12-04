#pragma once 
#include <vector> 
#include "Printer.h"
#include "WATCard.h"
_Task Groupoff {
    Printer& prt; 
    unsigned int numStudents; 
    unsigned int sodaCost; 
    unsigned int groupoffDelay; 
    unsigned int studentRequests = 0; 
    std::vector<WATCard::FWATCard> giftCardFutures; 
    std::vector<WATCard*> createdCards; 

	void main();
  public:
	Groupoff( Printer & prt, unsigned int numStudents, unsigned int sodaCost, unsigned int groupoffDelay );
    ~Groupoff(); 
	WATCard::FWATCard giftCard( unsigned int id );
}; // Groupoff 