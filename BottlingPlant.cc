#include "BottlingPlant.h"
#include "Printer.h"
#include "Truck.h"

void BottlingPlant::main() {
	prt.print(Printer::BottlingPlant, 'S');
    Truck* truck = new Truck(prt, nameServer, *this, numVendingMachines, maxStockPerFlavour);

    for (;;) {
        yield(timeBetweenShipments);

        // production run
        unsigned int total_bottles = 0;
        for (size_t i = 0; i < Flavours::NUM_OF_FLAVOURS; i += 1) {
            producedBottles[i] = prng(maxShippedPerFlavour + 1);
            total_bottles += producedBottles[i];
        }
        // production run

        prt.print(Printer::BottlingPlant, 'G', total_bottles);

        _Accept(~BottlingPlant) {
            shutdown = true;
            break;
        } or _Accept(getShipment) {
            prt.print(Printer::BottlingPlant, 'P');
        }

    }

    shutdown = true;
    try {
        _Accept(getShipment);
    } catch(uMutexFailure::RendezvousFailure &) {}

    delete truck;

    prt.print(Printer::BottlingPlant, 'E');
}

BottlingPlant::BottlingPlant( Printer & prt, NameServer & nameServer, unsigned int numVendingMachines,
	unsigned int maxShippedPerFlavour, unsigned int maxStockPerFlavour,
	unsigned int timeBetweenShipments ) :
	prt{prt},
	nameServer{nameServer},
	numVendingMachines{numVendingMachines},
	maxShippedPerFlavour{maxShippedPerFlavour},
	maxStockPerFlavour{maxStockPerFlavour},
	timeBetweenShipments{timeBetweenShipments},
	shutdown{false} { }

void BottlingPlant::getShipment( unsigned int cargo[] ) {
	if (shutdown) {
		_Throw Shutdown();
		return;
	}

	for (size_t i = 0; i < NUM_OF_FLAVOURS; i += 1) {
		cargo[i] = producedBottles[i];
	}
}