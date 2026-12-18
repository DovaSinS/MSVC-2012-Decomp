#include "lur.h"

// A block whose instruction range carries a visited flag.
struct VisitedBlock {
    VisitedBlock *next;             // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

// The visited flag is a single byte at +0x24 of an instruction.
struct VisitedTuple { char field_0[0x24]; unsigned char visited; };

// Clear the visited flag of every instruction from the header through the
// block that the loop's latch points at.
// @ 0x10191d30 forced 0,1,3,4,5,6,2
void __fastcall LurClearVisited(tagLOOP *loop)
{
    VisitedBlock *b = (VisitedBlock *)loop->header;
    for (; b != *(VisitedBlock **)loop->latch; b = b->next) {
        Tuple *instr = b->first;
        while ((instr = instr->next) != b->last)
            ((VisitedTuple *)instr)->visited = 0;
    }
}
