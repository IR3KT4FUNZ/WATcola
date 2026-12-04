#include "VendingMachine.h" 

#ifdef NOOUTPUT
#define PRINT( stmt )                    // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

unsigned int VendingMachine::countInventory() const { 
    unsigned int count = 0; 
    for ( unsigned int i = 0; i < BottlingPlant::Flavours::NUM_OF_FLAVOURS; i++ ) {
        count += currentInventory[i];
    } // for 

    return count; 
} // VendingMachine::countSoda 

void VendingMachine::main() {
    PRINT( prt.print( Printer::Vending, id, 'S', sodaCost ); )
    yield ( prng( 1, 3 ) );
    nameServer.VMregister( this );

    while ( true ) {
        try {
            _Accept( ~VendingMachine ) {
                PRINT( prt.print( Printer::Vending, id, 'E' ); )
                return; 
            } or _Accept( inventory ) {
                _Accept ( ~VendingMachine ) {
                    PRINT( prt.print( Printer::Vending, id, 'E' ); )
                    return; 
                } or _Accept ( restocked ) {}
            } or _Accept ( buy ) {} 
        } catch ( uMutexFailure::RendezvousFailure& ) {}
    } // while 
} // VendingMachine::main()

VendingMachine::VendingMachine( Printer & prt, NameServer & nameServer, unsigned int id, unsigned int sodaCost )
    : prt{ prt }
    , nameServer{ nameServer }
    , id{ id }
    , sodaCost{ sodaCost } 
    {
        for ( int i = 0; i < BottlingPlant::Flavours::NUM_OF_FLAVOURS; i++ ) {
            currentInventory[i] = 0; 
        } // for 
} // VendingMachine::VendingMachine 

void VendingMachine::buy( BottlingPlant::Flavours flavour, WATCard & card ) {
    unsigned int balance = card.getBalance(); 
    if ( card.getBalance() < sodaCost ) {
        PRINT( prt.print( Printer::Vending, id, 'F', balance ); )
        _Throw Funds(); 
    } // if 

    if ( currentInventory[ flavour ] == 0 ) {
        PRINT( prt.print( Printer::Vending, id, 'S', flavour ); )
        _Throw Stock(); 
    } // if 

    currentInventory[ flavour ]--; 

    if ( prng( 5 ) == 0 ) {
        PRINT( prt.print( Printer::Vending, id, 'A' ); )
        _Throw Free(); 
    } // if 
    card.withdraw( sodaCost ); 

    PRINT( prt.print( Printer::Vending, id, 'B', flavour, currentInventory[ flavour ] ); )
} // VendingMachine::buy

unsigned int* VendingMachine::inventory() {
    PRINT( prt.print( Printer::Vending, id, 'r' ); )
    return currentInventory; 
} // inventory 

void VendingMachine::restocked() {
    PRINT( prt.print( Printer::Vending, id, 'R', countInventory() ); )
} // restocked 

_Nomutex unsigned int VendingMachine::cost() const {
    return sodaCost; 
} // VendingMachine::cost

_Nomutex unsigned int VendingMachine::getId() const {
    return id; 
} // VendingMachine::getId
    
