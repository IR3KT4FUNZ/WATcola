#include "Truck.h" 
#include "VendingMachine.h"
#include <algorithm> 

#ifdef NOOUTPUT
#define PRINT( stmt )                    // expands to nothing
#else
#define PRINT( stmt ) stmt
#endif

unsigned int Truck::countInventory() const { 
    unsigned int count = 0; 
    for ( unsigned int i = 0; i < BottlingPlant::Flavours::NUM_OF_FLAVOURS; i++ ) {
        count += currentInventory[i];
    } // for 

    return count; 
} // Truck::countSoda 

bool Truck::hasSoda() const {
    for ( unsigned int i = 0; i < BottlingPlant::Flavours::NUM_OF_FLAVOURS; i++ ) {
        if ( currentInventory[i] > 0 ) {
            return true; 
        } // if 
    } // for 

    return false; 
} // Truck::hasSoda

void Truck::main() {
    PRINT( prt.print( Printer::Truck, 'S' ); )
    vendingMachineList = nameServer.getMachineList(); 

    while ( true ) {
        // yield to get coffee 
        yield( prng( 1, 10 ) );

        // obtain a new shipment of soda, ending the truck if the plant is closed 
        try {  
            plant.getShipment( currentInventory );
            PRINT( prt.print( Printer::Truck, 'P', countInventory() ); )
        } catch ( BottlingPlant::Shutdown& ) {
            PRINT( prt.print( Printer::Truck, 'E' ); )
            return; 
        } // try 

        // loop through machines to restock 
        for ( unsigned int i = 0; i < numVendingMachines; i++ ) {
            // the truck stops if it doesn't have soda 
            if ( !hasSoda() ) {
                break; 
            } // if 
        
            unsigned int machineIndex = (lastRestockedMachine + 1) % numVendingMachines; 
            PRINT( prt.print( Printer::Truck, 'd', vendingMachineList[ machineIndex ]->getId(), countInventory() ); )

            unsigned int* vendingMachineInventory = vendingMachineList[ machineIndex ]->inventory(); 
            unsigned int nonRestockedCount = 0; 

            for ( unsigned int flavour = 0; flavour < BottlingPlant::Flavours::NUM_OF_FLAVOURS; flavour++ ) {
                unsigned int missingSoda = maxStockPerFlavour - vendingMachineInventory[flavour];
                unsigned int restockAmount = std::min( missingSoda, currentInventory[ flavour ] );
                
                nonRestockedCount += missingSoda - restockAmount; 

                currentInventory[flavour] -= restockAmount; 
                vendingMachineInventory[flavour] += restockAmount; 
            } // for 

            if ( nonRestockedCount > 0 ) {
                PRINT( prt.print( Printer::Truck, 'U', vendingMachineList[ machineIndex ]->getId(), nonRestockedCount ); )
            }

            PRINT( prt.print( Printer::Truck, 'D', vendingMachineList[ machineIndex ]->getId(), countInventory() ); )

            vendingMachineList[ machineIndex ]->restocked(); 
            lastRestockedMachine = machineIndex; 
            
            // flat tire 
            if ( prng( 40 ) == 0 ) {
                PRINT( prt.print( Printer::Truck, 'F' ); )
                yield( 10 ); 
            } // if 

            // robbery 
            if ( prng( 20 ) == 0 ) {
                PRINT( prt.print( Printer::Truck, 'R', countInventory() ); )
                break; 
            } // if 
        } // for 
    }   
} // Truck::main

Truck::Truck( Printer & prt, NameServer & nameServer, BottlingPlant & plant, 
    unsigned int numVendingMachines, unsigned int maxStockPerFlavour ) 
    : prt{ prt }
    , nameServer{ nameServer } 
    , plant{ plant } 
    , numVendingMachines{ numVendingMachines } 
    , maxStockPerFlavour{ maxStockPerFlavour } {
        lastRestockedMachine = numVendingMachines - 1; 
} // Truck 