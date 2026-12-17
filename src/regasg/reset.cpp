// Resetting the register map of a basic block.
#include "regasg.h"

struct tagBV;
struct tagSBVNEXTPOS;
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
extern "C" void *__cdecl memset(void *, int, unsigned);

// @ 0x101e3ce0 exact
void __fastcall RegResetRegMap(Tuple *t)
{
    // The operand list that holds the destination registers starts at 0x28 in this object's Tuple.
    for (Tuple *u = *(Tuple **)((char *)t + 0x28); u; u = u->next) {
        memset(tls_0.regmap, 0, 0x580);
        char pos[12];
        for (unsigned r = SbvNextEx((tagBV *)*(void **)((char *)u + 0x40), (tagSBVNEXTPOS *)pos); r != -1;
             r = SbvNextEx(0, (tagSBVNEXTPOS *)pos)) {
            tls_0.regmap[r] = (tagSYM *)((char *)tls_0.temp + r * 0x64);
        }
        break;
    }
}
