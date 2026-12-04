#include "Groupoff.h"
#include <utility> 

#ifdef NOOUTPUT
#define PRINT( stmt )                                                                                               // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

void Groupoff::main() {
    PRINT( prt.print( Printer::Groupoff, 'S' ); )

    while ( studentRequests < numStudents ) {
        _Accept( giftCard );
    } // while 

    std::vector<unsigned int> studentIds( numStudents );                                                            // used to efficiently implement the random student generation
    for ( unsigned int i = 0; i < numStudents; i++ ) {
        studentIds.push_back(i);
    } // for 

    while ( studentRequests > 0 ) {
        _Accept( ~Groupoff ) {
            PRINT( prt.print( Printer::Groupoff, 'E' ); )
            return; 
        } _Else { 
            yield( groupoffDelay );
            unsigned int randomFutureIndex = prng( studentRequests );
            
            WATCard* createdCard = new WATCard(); 
            createdCards.push_back( createdCard );
            createdCard->deposit( sodaCost );
            giftCardFutures[ studentIds[ randomFutureIndex ] ]( createdCard ); 
            
            PRINT( prt.print( Printer::Groupoff, 'G', studentIds[ randomFutureIndex ], sodaCost); )

            std::swap( studentIds[ randomFutureIndex ], studentIds.back() );
            studentIds.pop_back(); 
            studentRequests--; 
        } // _Accept
    } // while 
    PRINT( prt.print( Printer::Groupoff, 'E' ); )
} // Groupoff::main

Groupoff::Groupoff( Printer & prt, unsigned int numStudents, unsigned int sodaCost, unsigned int groupoffDelay )
    : prt{ prt }
    , numStudents{ numStudents }
    , sodaCost{ sodaCost }
    , groupoffDelay{ groupoffDelay }
    , giftCardFutures( numStudents ) {}

Groupoff::~Groupoff() {
    for ( auto createdCard : createdCards ) {
        delete createdCard; 
    } // for 
} // Groupoff::~Groupoff 

WATCard::FWATCard Groupoff::giftCard( unsigned int id ) {
    studentRequests++; 
    return giftCardFutures[ id ];
} // Groupoff::giftCard