#include "Printer.h"

#include <iostream>
using namespace std;

unsigned int Printer::column(Kind kind, unsigned int lid) {
	switch (kind) {
		case Student:
			return NUM_SINGLE_COLS + lid;
		case Vending:
			return NUM_SINGLE_COLS + numStudents + lid;
		case Courier:
			return NUM_SINGLE_COLS + numStudents + numVendingMachines + lid;
		default:
			return kind;
	}
}

void Printer::store(unsigned int col, char state, int value1, int value2) {
	if (buffer[col].set) flush();

	buffer[col].set = true;
	buffer[col].state = state;
	buffer[col].value1 = value1;
	buffer[col].value2 = value2;
}

void Printer::flush() {
	// find last column with data
	int last = -1;
	for (size_t i = 0; i < num_cols; i += 1) {
		if (buffer[i].set) last = i;
	}

	if (last == -1) return;

	for (int i = 0; i <= last; i += 1) {
		if (i != 0) cout << '\t';
		if (!buffer[i].set) continue;

		cout << buffer[i].state;
		// cout << buffer[i].value
		if (buffer[i].value1 >= 0) cout << buffer[i].value1;
		if (buffer[i].value2 >= 0) cout << ',' << buffer[i].value2;

		buffer[i].set = false;
	}
	cout << endl;
}

Printer::Printer( unsigned int numStudents, unsigned int numVendingMachines, unsigned int numCouriers ) :
	numStudents{numStudents},
	numVendingMachines{numVendingMachines},
	numCouriers{numCouriers} {

	num_cols = NUM_SINGLE_COLS + numStudents + numVendingMachines + numCouriers;
	buffer = new Cell[num_cols];

	cout << "Parent\tGropoff\tWATOff\tNames\tTruck\tPlant";	// "gropoff"?
	for (size_t i = 0; i < numStudents; i += 1) {
		cout << "\tStud" << i;
	}
	for (size_t i = 0; i < numVendingMachines; i += 1) {
		cout << "\tMach" << i;
	}
	for (size_t i = 0; i < numCouriers; i += 1) {
		cout << "\tCour" << i;
	}
	cout << endl;

	for (size_t i = 0; i < num_cols; i += 1) {
		if (i != 0) cout << '\t';
		cout << "*******";
	}
	cout << endl;
}

Printer::~Printer() {
	flush();
	cout << "***********************" << endl;
	delete [] buffer;
}

void Printer::print( Kind kind, char state ) {
	store(column(kind, 0), state, -1, -1);
}

void Printer::print( Kind kind, char state, unsigned int value1 ) {
	store(column(kind, 0), state, value1, -1);
}

void Printer::print( Kind kind, char state, unsigned int value1, unsigned int value2 ) {
	store(column(kind, 0), state, value1, value2);
}

void Printer::print(Kind kind, unsigned int lid, char state) {
	store(column(kind, lid), state, -1, -1);
}

void Printer::print(Kind kind, unsigned int lid, char state, unsigned int value1) {
	store(column(kind, lid), state, value1, -1);
}

void Printer::print(Kind kind, unsigned int lid, char state, unsigned int value1, unsigned int value2) {
	store(column(kind, lid), state, value1, value2);
}