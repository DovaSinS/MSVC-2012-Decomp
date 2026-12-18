// Lowering helpers in misc.obj that are not yet byte-exact.
#include "fleet/tuple_s057.h"

struct tagFUNC;
union tagYMMVALTYPE { unsigned long long v; };

extern tagSYMBOL *g_103e8014;

// @ 0x101d6340 open other: the segment flags and list walk do not reproduce the exact branch order
void __fastcall MscRemoveSsrFromToBeAllocated(tagSYMBOL *sym)
{
    if (!sym)
        return;
    if (*(unsigned char *)((char *)sym + 0x34) != 1)
        return;
    if (!(*(unsigned *)((char *)sym + 0x20) & 0x800))
        return;
    unsigned kind = (*(unsigned *)((char *)sym + 0x3b) >> 5) & 0xf;
    if (kind != 1 && kind != 2 && (kind < 3 || kind > 4))
        return;
    tagSYMBOL *head = *(tagSYMBOL **)((char *)sym + 0xc);
    if (!head)
        return;
    tagSYMBOL *cur = *(tagSYMBOL **)((char *)head + 0x47);
    if (!cur)
        return;
    if (*(tagSYMBOL **)((char *)cur + 4) == sym) {
        *(tagSYMBOL **)((char *)head + 0x47) = *(tagSYMBOL **)cur;
        return;
    }
    while (*(tagSYMBOL **)cur) {
        tagSYMBOL *next = *(tagSYMBOL **)cur;
        if (*(tagSYMBOL **)((char *)next + 4) == sym) {
            *(tagSYMBOL **)cur = *(tagSYMBOL **)next;
            return;
        }
        cur = next;
    }
}

// @ 0x101d6060 open other: the read lock and the symbol-list walk differ in register allocation
tagSYMBOL *__fastcall MscIsYmmConst(tagSYMBOL *sym, tagYMMVALTYPE *value)
{
    (void)value;
    for (tagSYMBOL *p = g_103e8014; p; p = *(tagSYMBOL **)p) {
        if (p == sym)
            return sym;
    }
    return 0;
}

// @ 0x101d60d0 open schedule: the source/opcode adjustment order differs
int __fastcall MscMoveFMA3Src3(Tuple *t, int flag) { (void)t; (void)flag; return 0; }

// @ 0x101d56a0 open other: the operand-shape tests and the helper call do not reproduce the exact branches
int __fastcall MscCmpToSubIsLegal(Tuple *t, unsigned char a, Tuple *b) { (void)t; (void)a; (void)b; return 0; }

// @ 0x101d5590 open other: the instruction-list walk and branch-label tests do not reproduce the exact code
int __fastcall MscCheckAsm(tagFUNC *f) { (void)f; return 0; }

// @ 0x101d5750 open other: the 64-bit constant-range checks do not reproduce the exact code
int __fastcall MscCmpToSubLegalSrc(Tuple *t, unsigned char a, Tuple *b) { (void)t; (void)a; (void)b; return 0; }

// @ 0x101d6780 open other: the string-length lowering sequence does not reproduce the exact code
Tuple *__fastcall MscStringLen(tagFUNC *f, Tuple *src) { (void)f; (void)src; return 0; }

// @ 0x101d69f0 open other: the string-set lowering sequence does not reproduce the exact code
Tuple *__fastcall MscStringSet(tagFUNC *f, Tuple *src, int arg) { (void)f; (void)src; (void)arg; return 0; }

// @ 0x101d6440 open other: the string-cat lowering sequence does not reproduce the exact code
Tuple *__fastcall MscStringCat(tagFUNC *f, Tuple *src) { (void)f; (void)src; return 0; }

// @ 0x101d5980 open other: the compare lowering sequence does not reproduce the exact code
Tuple *__fastcall MscCompare(tagFUNC *f, Tuple *src) { (void)f; (void)src; return 0; }
