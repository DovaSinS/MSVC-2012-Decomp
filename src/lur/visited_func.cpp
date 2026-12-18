#include "tuple.h"

struct tagFUNC;

// A block whose instruction range carries a visited flag.
struct VisitedBlock {
    VisitedBlock *next;             // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct FuncBlockList { VisitedBlock *head; };

// The visited flag is a single byte at +0x24 of an instruction.
struct VisitedTuple { char field_0[0x24]; unsigned char visited; };

// @ 0x10086780 forced 0,1,3,4,5,6,2
void __fastcall LurClearVisited(tagFUNC *func)
{
    FuncBlockList *list = *(FuncBlockList **)((char *)func + 8);
    for (VisitedBlock *b = list->head; b; b = b->next) {
        Tuple *instr = b->first;
        while ((instr = instr->next) != b->last)
            ((VisitedTuple *)instr)->visited = 0;
    }
}
