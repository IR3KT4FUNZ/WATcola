#pragma once
#include "Bank.h"

_Monitor Bank {
	struct StudentInfo {
		unsigned int balance = 0;
	}; // idek if u need anything else

	unsigned int numStudents;
	StudentInfo *bankinfo;

	uCondition *sufficient;

  public:
	Bank( unsigned int numStudents );
	~Bank();
	void deposit( unsigned int id, unsigned int amount );
	void withdraw( unsigned int id, unsigned int amount );
};