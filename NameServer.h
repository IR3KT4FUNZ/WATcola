#pragma once

#include "NameServer.h"

#include "Printer.h"
#include "VendingMachine.h"

_Monitor Printer;
_Task VendingMachine;

_Task NameServer {
	void main();

	Printer & prt;
	unsigned int numVendingMachines;
	unsigned int numStudents;
	unsigned int *students_machines;
	VendingMachine **available_machines;
	unsigned int numRegistered;

  public:
	NameServer(Printer & prt, unsigned int numVendingMachines, unsigned int numStudents);
	~NameServer();
	void VMregister( VendingMachine *vendingmachine );
	VendingMachine *getMachine( unsigned int id ) __attribute__(( warn_unused_result ));
	VendingMachine **getMachineList() __attribute__(( warn_unused_result ));
};