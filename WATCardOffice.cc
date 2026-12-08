#include "WATCardOffice.h"

#ifdef NOOUTPUT
#define PRINT( stmt )                    // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

// WATCardOffice 
void WATCardOffice::main() {
    PRINT( prt.print( Printer::WATCardOffice, 'S' ); )
    // create courier pool 
    uArray( WATCardOffice::Courier, couriers, numCouriers );
    for ( unsigned int i = 0; i < numCouriers; i++ ) {
        couriers[i]( prt, *this, bank, i ); 
    } // for 

    while ( true ) {
        _Accept( ~WATCardOffice ) {
            for ( unsigned int i = 0; i < numCouriers; i++ ) {
                jobQueue.push( new Job( Args{ nullptr, 0, 0, true } ) ); 
                _Accept( requestWork ); 
            } // for 
            PRINT( prt.print( Printer::WATCardOffice, 'E' ); ) 
            break; 
        } or _Accept ( create || transfer ) {
        } or _When ( !jobQueue.empty() ) _Accept ( requestWork ) {} // _Accept
    } // while 
} // WATCardOffice::main 

WATCardOffice::WATCardOffice( Printer & prt, Bank & bank, unsigned int numCouriers )
    : prt{ prt }
    , bank{ bank }
    , numCouriers{ numCouriers } {
} // WATCardOffice::WATCardOffice

WATCard::FWATCard WATCardOffice::enqueueJob( unsigned int sid, unsigned int amount, WATCard* card ) {
    Job* job = new Job( Args{ card, sid, amount } );
    jobQueue.push( job ); 
    return job->result;
}

WATCard::FWATCard WATCardOffice::create( unsigned int sid, unsigned int amount ) {
    WATCard* card = new WATCard();
    PRINT( prt.print( Printer::WATCardOffice, 'C', sid, amount ); ) 
    return enqueueJob( sid, amount, card ); 
} // WATCardOffice::create 

WATCard::FWATCard WATCardOffice::transfer( unsigned int sid, unsigned int amount, WATCard * card ) {
    PRINT( prt.print( Printer::WATCardOffice, 'T', sid, amount ); ) 
    return enqueueJob( sid, amount, card ); 
} // WATCardOffice::transfer

WATCardOffice::Job* WATCardOffice::requestWork() {
    Job* job = jobQueue.front(); 
    jobQueue.pop(); 
    PRINT( prt.print( Printer::WATCardOffice, 'W' ); ) 
    return job; 
} // WATCardOffice::requestWork

// courier member functions 
void WATCardOffice::Courier::main() {
    PRINT( prt.print( Printer::Courier, id, 'S' ); )
    while ( true ) {
        Job* job = watCardOffice.requestWork();

        if ( job->args.stop ) {
            delete job; 

            PRINT( prt.print( Printer::Courier, id, 'E' ); )
            return;
        } // if 

        PRINT( prt.print( Printer::Courier, id, 't', job->args.sid, job->args.amount ); )
        bank.withdraw( job->args.sid, job->args.amount );
        job->args.card->deposit( job->args.amount );

        if ( prng( 6 ) == 0 ) {
            job->result( new WATCardOffice::Lost );
            PRINT( prt.print( Printer::Courier, id, 'L', job->args.sid ); )
            delete job->args.card;  
        } else { 
            job->result( job->args.card );  
            PRINT( prt.print( Printer::Courier, id, 'T', job->args.sid, job->args.amount ); )
        } // if 

        delete job; 
    } // while 
} // WATCardOffice::Courier::main 

WATCardOffice::Courier::Courier( Printer& prt, WATCardOffice& watCardOffice, Bank& bank, unsigned int id )
    : prt{ prt } 
    , watCardOffice{ watCardOffice } 
    , bank{ bank }
    , id{ id } {}
