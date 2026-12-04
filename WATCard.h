#pragma once
#include <uFuture.h> 

class WATCard {

    unsigned int balance = 0; 

	WATCard( const WATCard & ) = delete;	                                    // prevent copying
	WATCard( const WATCard && ) = delete;
	WATCard & operator=( const WATCard & ) = delete;
	WATCard & operator=( const WATCard && ) = delete;

  public:

	typedef Future_ISM<WATCard *> FWATCard;	                                    // future watcard pointer
	WATCard();
	void deposit( unsigned int amount );
	void withdraw( unsigned int amount );                                       // assume amount <= balance, vending machine should call getBalance beforehand 
	unsigned int getBalance();

}; // WATCard
