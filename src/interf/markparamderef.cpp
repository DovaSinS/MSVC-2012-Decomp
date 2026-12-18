// Marking a parameter as dereferenced so the alias analysis sees the use.
#include "internal.h"

extern __declspec(thread) int tls_dd00;
extern __declspec(thread) unsigned char tls_ec90;
extern __declspec(thread) tagBV *tls_ec94;
extern __declspec(thread) tagBV *tls_ec98;
extern int CGnodes;

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 g_100013b4[];

unsigned __fastcall ItfGetDummyDefNo(tagSYM *sym);
struct tagSBV;
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned bit);

struct ExtraInfo { char pad[0x3b]; unsigned char byte_3b; };

// @ 0x100d36e0 open regalloc: the original keeps the sym in esi and the TLS base in edi, tests `byte [edi+0xec90]` with two separate `test`/`jne` instructions and reaches SbvGetOrAddNode with the bit count in esi; this build folds the kind tests and uses different registers for the two bit-set paths. The `CGnodes`/tls_dd00 early exits are also placed differently.
void __fastcall ItfMarkParamDeref(tagSYM *sym)
{
    if (!CGnodes || tls_dd00)
        return;
    if (sym->byte_8 != 5)
        return;
    if (!(*(unsigned char *)((char *)sym + 9) & 8))
        return;
    if (*(int *)((char *)sym->field_c + 0x10))
        return;
    unsigned kind = ((ExtraInfo *)sym->field_4)->byte_3b & 0x1f;
    if (kind != 3 && kind != 0xc && kind != 4)
        return;
    if (tls_ec90 & 1) {
        unsigned n = ItfGetDummyDefNo(sym);
        SbvSetBit(tls_ec94, n);
    } else if (tls_ec90 & 2) {
        unsigned n = ItfGetDummyDefNo(sym);
        tagSBV *node = SbvGetOrAddNode(tls_ec98, n);
        *(unsigned __int64 *)((char *)node + 4) |= BIT_masks[n & 0x3f];
        *(unsigned __int64 *)((char *)node + 8) |= g_100013b4[n & 0x3f];
    }
}
