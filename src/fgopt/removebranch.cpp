#include "tuple.h"

void __fastcall FgRemoveDeadCodeBeforeBranch(Tuple *t);
void __fastcall RemoveBranch(Tuple *t);

// @ 0x1007cd00 open schedule: the cold block tests the range bounds separately and in a different order
// The original tests op >= 0x71d before the exception set {0x627,0x63f,0x6ae,0x6af}
// inside its cold block; ours tests the exceptions first. The compiler also keeps the two
// bound tests separate there, whereas ours would fold op > 0x5bb && op < 0x71d into one range.
void __fastcall FgRemoveBranch(Tuple *t)
{
    if (t->field_3c != 0) {
        FgRemoveDeadCodeBeforeBranch(t);
    } else {
        unsigned op = t->opcode;
        if (op == 0x54d || (op > 0x5bb && op != 0x627 && op != 0x63f &&
                            op != 0x6ae && op != 0x6af && op < 0x71d))
            FgRemoveDeadCodeBeforeBranch(t);
    }
    RemoveBranch(t);
}
