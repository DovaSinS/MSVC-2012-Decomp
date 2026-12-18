#include "symtab.h"

// @ 0x10101b40 exact
void FESYMMAP::SetBeSym(tagSYMBOL *sym, tagSYM *beSym)
{
    GetEntry(sym, true, false)->beSym = beSym;
}

// @ 0x10084f20 exact
int FESYMMAP::GetIsExpanding(tagSYMBOL *sym)
{
    MapEntry *entry = GetEntry(sym, false, false);
    return entry ? entry->isExpanding : 0;
}

// @ 0x10197ed0 exact
int FESYMMAP::GetIsBottomUpSafe(tagSYMBOL *sym)
{
    MapEntry *entry = GetEntry(sym, false, false);
    return entry ? entry->isBottomUpSafe : 0;
}

// The compiled method always sets the flag, ignoring the second argument.
// @ 0x100f54a0 exact
void FESYMMAP::SetIsBottomUpSafe(tagSYMBOL *sym, int)
{
    GetEntry(sym, true, false)->isBottomUpSafe = 1;
}

// @ 0x1019b240 exact
void FESYMMAP::SetIsVisited(tagSYMBOL *sym, int value)
{
    MapEntry *entry = GetEntry(sym, true, false);
    entry->isVisited = value;
}
