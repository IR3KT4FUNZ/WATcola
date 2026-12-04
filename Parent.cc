#include "Parent.h"

#ifdef NOOUTPUT
#define PRINT( stmt )                    // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

void Parent::main() {
    PRINT( prt.print( Printer::Parent, 'S' ); )
    unsigned int total = 0; 
    while (true) { 
        _Accept( ~Parent ) {
            PRINT( prt.print( Printer::Parent, 'E', total ); )
            break; 
        } _Else { 
            unsigned int randomStudent = prng( numStudents );
            yield( parentalDelay );
            if ( prng( 20 ) == 0 ) {
                bank.deposit( randomStudent, 10 );
                total += 10; 
                PRINT( prt.print( Printer::Parent, 'G', randomStudent, 10 ); )
            } else { 
                unsigned int amount = prng( 1, 3 ); 
                bank.deposit( randomStudent, amount ); 
                total += amount; 
                PRINT( prt.print( Printer::Parent, 'R', randomStudent, amount ); )
            } // if 
        } // _Accept 
    } // while  
} // main

Parent::Parent( Printer & prt, Bank & bank, unsigned int numStudents, unsigned int parentalDelay )
    : prt{ prt }
    , bank{ bank }
    , numStudents{ numStudents }
    , parentalDelay{ parentalDelay } {}
