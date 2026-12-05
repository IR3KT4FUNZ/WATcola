#include <uC++.h>
#include "config.h"
#include <uPRNG.h> 
#include "Printer.h" 
#include "Bank.h" 
#include "Parent.h" 
#include "WATCardOffice.h" 
#include "Groupoff.h" 
#include "NameServer.h" 
#include "VendingMachine.h" 
#include "Student.h"
#include <iostream> 

// pgmain
int main(int argc, char *argv[]) {
	const char *config_file = "soda.config";
	int seed = -1;
	int processors = 1;
	struct cmd_error{}; 

	try {
		switch ( argc ) {
			case 4: if ( strcmp( argv[3], "d" ) != 0 && ( processors = convert( argv[3] ) ) <= 0 ) throw cmd_error();
			case 3: if ( strcmp( argv[2], "d" ) != 0 && ( seed = convert( argv[2] ) ) <= 0 ) throw cmd_error();
			case 2: if ( strcmp( argv[1], "d" ) != 0 ) config_file = argv[1];
			case 1: break;                                            // use all defaults
			default: throw cmd_error();
		} // switch
	} catch (...) {
		std::cerr << "Usage: " << argv[0] << " [ config-file | 'd' (default file soda.config) [ seed (> 0) | 'd' (default random) [ processors (> 0) | 'd' (default 1) ] ] ]" << std::endl;
		exit(EXIT_FAILURE);
	} // try

	if (seed != -1) set_seed(seed);

	ConfigParms cparms;
	processConfigFile(config_file, cparms);

	uProcessor p[processors - 1];
	{
		Printer printer(cparms.numStudents, cparms.numVendingMachines, cparms.numCouriers);
		Bank bank(cparms.numStudents);
		Parent parent(printer, bank, cparms.numStudents, cparms.parentalDelay);
		WATCardOffice card_office(printer, bank, cparms.numCouriers);
		Groupoff groupoff(printer, cparms.numStudents, cparms.sodaCost, cparms.groupoffDelay);
		NameServer name_server(printer, cparms.numVendingMachines, cparms.numStudents);

		VendingMachine *machines[cparms.numVendingMachines];
		for (unsigned int i = 0; i < cparms.numVendingMachines; i += 1) {
			machines[i] = new VendingMachine(printer, name_server, i, cparms.sodaCost);
		}

		BottlingPlant *plant = new BottlingPlant(printer, name_server, cparms.numVendingMachines,
			cparms.maxShippedPerFlavour, cparms.maxStockPerFlavour, cparms.timeBetweenShipments);

		Student *students[cparms.numStudents];
		for (unsigned int i = 0; i < cparms.numStudents; i += 1) {
			students[i] = new Student(printer, name_server, card_office, groupoff, i, cparms.maxPurchases);
		}

		for (unsigned int i = 0; i < cparms.numStudents; i += 1) {
			delete students[i]; // waits
		}

		// let it do its final delivery
		delete plant;
		for (unsigned int i = 0; i < cparms.numVendingMachines; i += 1) {
			delete machines[i]; // waits
		}
	}
}