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

// pgmain
int main(int argc, char *argv[]) {
	const char *config_file = "soda.config";
	int seed = -1;
	int processors = 1;

	// do wtv parsing here
	try {
		// wtv
	} catch (...) {
		// ....
		exit(EXIT_FAILURE);
	}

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