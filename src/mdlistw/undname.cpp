// The symbol-list walkers that print comments and symbol details.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4300 open other: the original reserves one unused stack slot with push ecx / pop ecx; no plain source form produces it
unsigned char __fastcall LiMdWvmUndnameComment(tagSYMBOL *symbol, unsigned char multi)
{
    unsigned char result = multi;
    if (*symbol->name == '?')
        result = (unsigned char)LiUndnameComment(symbol, result);
    return result;
}
