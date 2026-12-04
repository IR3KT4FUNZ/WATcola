#pragma once 
#include "Printer.h" 
#include "NameServer.h"
#include "BottlingPlant.h"

_Task Truck {

    Printer& prt; 
    NameServer& nameServer; 
    BottlingPlant& plant; 
    unsigned int numVendingMachines; 
    unsigned int maxStockPerFlavour; 
    unsigned int currentInventory[BottlingPlant::NUM_OF_FLAVOURS];
    unsigned int lastRestockedMachine; 
    VendingMachine** vendingMachineList; 

    unsigned int countInventory() const; 
    bool hasSoda() const; 
	void main();
  public:
	Truck( Printer & prt, NameServer & nameServer, BottlingPlant & plant,
		   unsigned int numVendingMachines, unsigned int maxStockPerFlavour );
}; // Truck 
