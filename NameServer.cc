#include "NameServer.h"
#include "Printer.h"
#include "VendingMachine.h"

void NameServer::main() {
	prt.print(Printer::NameServer, 'S');

	for (;;) {
		_Accept(~NameServer) {
			break;
		} or _When(numRegistered < numVendingMachines) _Accept(VMregister) {
		} or _When(numRegistered == numVendingMachines) _Accept(getMachine || getMachineList) {
		}
	}

	prt.print(Printer::NameServer, 'E');
}

NameServer::NameServer(Printer & prt, unsigned int numVendingMachines, unsigned int numStudents) :
	prt{prt},
	numVendingMachines{numVendingMachines},
	numStudents{numStudents},
	students_machines{new unsigned int[numStudents]},
	available_machines{new VendingMachine *[numVendingMachines]},
	numRegistered{0} {

	for (unsigned int sid = 0; sid < numStudents; sid += 1) {
		students_machines[sid] = sid % numVendingMachines;
	}
}

NameServer::~NameServer() {
	delete [] students_machines;
	delete [] available_machines;
}

void NameServer::VMregister( VendingMachine *vendingmachine ) {
	prt.print(Printer::NameServer, 'R', vendingmachine->getId());
	available_machines[numRegistered] = vendingmachine;
	numRegistered += 1;
}

VendingMachine *NameServer::getMachine( unsigned int id ) {
	VendingMachine *cur_machine = available_machines[students_machines[id]];
	students_machines[id] = (students_machines[id] + 1) % numVendingMachines;

	// getId is nomutex so no issue
	prt.print(Printer::NameServer, 'N', id, cur_machine->getId());
	return cur_machine;
}

VendingMachine **NameServer::getMachineList() {
	return available_machines;
}
