#pragma once
#include "BottlingPlant.h"

_Monitor Printer;
_Task NameServer;

_Task BottlingPlant {
	void main();

	Printer & prt;
	NameServer & nameServer;
	unsigned int numVendingMachines
	unsigned maxShippedPerFlavour
	unsigned int maxStockPerFlavour;
	unsigned int timeBetweenShipments;
	unsigned int producedBottles[4];
	bool shutdown; // flag variable - how tf else do u

  public:
	enum Flavours { BLACK_CHERRY, CREAM_SODA, ROOT_BEER, JAZZ_LIME, NUM_OF_FLAVOURS };	// flavours of soda (YOU DEFINE)
	_Exception Shutdown {};					// shutdown plant

	BottlingPlant( Printer & prt, NameServer & nameServer, unsigned int numVendingMachines,
		unsigned int maxShippedPerFlavour, unsigned int maxStockPerFlavour,
		unsigned int timeBetweenShipments );

	~BottlingPlant();

	void getShipment( unsigned int cargo[] );
};