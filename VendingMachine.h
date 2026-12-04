#pragma once 
#include "Printer.h" 
#include "NameServer.h" 
#include "BottlingPlant.h"
#include "WATCard.h"

_Task VendingMachine {
    Printer& prt; 
    NameServer& nameServer; 
    unsigned int id; 
    unsigned int sodaCost; 
    unsigned int currentInventory[BottlingPlant::NUM_OF_FLAVOURS];
	
	unsigned int countInventory() const; 
	void main();
  public:

	_Exception Funds {};					// insufficient funds
	_Exception Stock {};					// flavour out of stock
	_Exception Free {};						// free, advertisement
	VendingMachine( Printer & prt, NameServer & nameServer, unsigned int id, unsigned int sodaCost );
	void buy( BottlingPlant::Flavours flavour, WATCard & card );
	unsigned int * inventory() __attribute__(( warn_unused_result ));
	void restocked();
	_Nomutex unsigned int cost() const;
	_Nomutex unsigned int getId() const;

}; // VendingMachine 
