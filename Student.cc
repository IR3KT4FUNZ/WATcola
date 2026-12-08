#include "Student.h"

#include "BottlingPlant.h"

void Student::main() {
    unsigned int num_bottles = prng(1, maxPurchases);
    BottlingPlant::Flavours favourite_flavour = (BottlingPlant::Flavours)prng(BottlingPlant::Flavours::NUM_OF_FLAVOURS);

    prt.print(Printer::Student, sid, 'S', favourite_flavour, num_bottles);

    WATCard::FWATCard fwat_card = cardOffice.create(sid, WAT_CARD_START_AMT);
    WATCard::FWATCard fgift_card = groupoff.giftCard(sid);
    
    VendingMachine *cur_machine = nameServer.getMachine(sid);
    prt.print(Printer::Student, sid, 'V', cur_machine->getId());

    unsigned int free_sodas = 0;

    for (size_t i = 0; i < num_bottles; i += 1) {
        WATCard *cur_card;

        for (;;) {
            yield(prng(1, 10)); // needed before each purchase attempt

            _Select(fgift_card) {
                cur_card = fgift_card();
            } or _Select(fwat_card) {
                try {
                    cur_card = fwat_card();
                } catch (WATCardOffice::Lost &) {
                    fwat_card = cardOffice.create(sid, WAT_CARD_START_AMT);
                    prt.print(Printer::Student, sid, 'L');
                    continue;
                }
            }

            try {
                cur_machine->buy(favourite_flavour, *cur_card);
                if (fgift_card.available() && cur_card == fgift_card()) { // if not available, cur_card definitelys not gift card
                    prt.print(Printer::Student, sid, 'G', favourite_flavour, cur_card->getBalance());
                    fgift_card.reset();
                } else {
                    prt.print(Printer::Student, sid, 'B', favourite_flavour, cur_card->getBalance());
                }
                break;
            } catch (VendingMachine::Funds &) {
                // SHOULD NOT BE A GIFT CARD
                assert(!fgift_card.available() || cur_card != fgift_card());
                fwat_card = cardOffice.transfer(sid, WAT_CARD_START_AMT + cur_machine->cost(), cur_card);
                continue;
            } catch (VendingMachine::Stock &) {
                cur_machine = nameServer.getMachine(sid);
                prt.print(Printer::Student, sid, 'V', cur_machine->getId());
            } catch (VendingMachine::Free &) {
                prt.print(Printer::Student, sid, 'A', favourite_flavour);
                if (prng(2) == 0) {
                    yield(ADVERTISEMENT_DELAY);
                } else {
                    prt.print(Printer::Student, sid, 'X');
                }

                free_sodas += 1;
                continue;
            }
        }
    }

    // for when you only buy once and use a gift card
    try {
        delete fwat_card();
    } catch (WATCardOffice::Lost &) {}

    prt.print(Printer::Student, sid, 'E', num_bottles + free_sodas, free_sodas);
}

Student::Student( Printer & prt, NameServer & nameServer, WATCardOffice & cardOffice, Groupoff & groupoff,
			 unsigned int id, unsigned int maxPurchases ) : 
		prt{prt},
		nameServer{nameServer},
		cardOffice{cardOffice},
		groupoff{groupoff},
		sid{id},
		maxPurchases{maxPurchases} { }