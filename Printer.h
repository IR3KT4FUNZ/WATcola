#pragma once

#include "Printer.h"

_Monitor Printer {
  public: 
	enum Kind { Parent, Groupoff, WATCardOffice, NameServer, Truck, BottlingPlant, Student, Vending, Courier };

  private: 
	struct Cell {
		bool set = false;
		char state;
		// -1 means not set
		int value1;
		int value2;
	};

	static const unsigned int NUM_SINGLE_COLS = 6;

	unsigned int numStudents, numVendingMachines, numCouriers;
	unsigned int num_cols;
	Cell *buffer;

	unsigned int column(Kind kind, unsigned int lid);
	void store(unsigned int col, char state, int value1, int value2);
	void flush();

	public:

		Printer( unsigned int numStudents, unsigned int numVendingMachines, unsigned int numCouriers );
		~Printer();

		void print( Kind kind, char state );
		void print( Kind kind, char state, unsigned int value1 );
		void print( Kind kind, char state, unsigned int value1, unsigned int value2 );
		void print(Kind kind, unsigned int lid, char state);
		void print(Kind kind, unsigned int lid, char state, unsigned int value1);
		void print(Kind kind, unsigned int lid, char state, unsigned int value1, unsigned int value2);
};