#include "Bank.h"

Bank::Bank( unsigned int numStudents ) : 
		numStudents{numStudents}, 
		bankinfo{new StudentInfo[numStudents]},
		sufficient{new uCondition[numStudents]} {}

Bank::~Bank() {
	delete [] bankinfo; 
	delete [] sufficient; 
}

void Bank::deposit( unsigned int id, unsigned int amount ) {
    bankinfo[id].balance += amount;
	sufficient[id].signal();
}

void Bank::withdraw( unsigned int id, unsigned int amount ) {
    while (bankinfo[id].balance < amount) sufficient[id].wait();
	bankinfo[id].balance -= amount;
}
