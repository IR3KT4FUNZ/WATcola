#pragma once
#include "Printer.h"
#include "Bank.h"
#include "WATCard.h"
#include <queue> 

_Task WATCardOffice {
	struct Args {
		WATCard* card; 
		unsigned int sid; 
		unsigned int amount; 
		bool stop = false; 
	};

	struct Job {							// marshalled arguments and return future
		Args args;							// call arguments (YOU DEFINE "Args")
		WATCard::FWATCard result;			// return future
		Job( Args args ) : args( args ) {}
	};

	_Task Courier {							// communicates with bank 
		Printer& prt; 
		WATCardOffice& watCardOffice; 
		Bank& bank; 
		unsigned int id; 

		void main(); 

	  public: 
		Courier( Printer& prt, WATCardOffice& watCardOffice, Bank& bank, unsigned int id );
	};

	Printer& prt; 
	Bank& bank; 
	unsigned int numCouriers; 
	std::queue<Job*> jobQueue; 

	WATCard::FWATCard enqueueJob( unsigned int sid, unsigned int amount, WATCard* card );
	void main();

  public:
	_Exception Lost {};						// lost WATCard
	WATCardOffice( Printer & prt, Bank & bank, unsigned int numCouriers );
	WATCard::FWATCard create( unsigned int sid, unsigned int amount ) __attribute__(( warn_unused_result ));
	WATCard::FWATCard transfer( unsigned int sid, unsigned int amount, WATCard * card ) __attribute__(( warn_unused_result ));
	Job * requestWork() __attribute__(( warn_unused_result ));

}; // WATCardOffice 
