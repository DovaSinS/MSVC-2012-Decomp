// The hash table of global registers of the old allocator (color.obj).
#include <string.h>

struct tagBV;
struct tagSYM {
    char field_0[0x20];
    unsigned globalRegno;                               // 0x20
    tagBV *livebv;                                      // 0x24
    char field_28[0xc];
    tagSYM *classNext;                                  // 0x34
    char field_38[0x2c];
};                                                      // 0x64 bytes

extern __declspec(thread) tagSYM *tls_ca20[0x400];      // hash table by global register number
extern __declspec(thread) tagSYM *tls_da20;             // list of global registers
extern __declspec(thread) tagSYM *tls_df20;             // free symbols

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
tagSYM *__fastcall RemoveFromList(tagSYM *sym, tagSYM *list);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall BvFreePbv(tagBV *bv);
extern const unsigned short g_100277b0[];

// @ 0x10197a70 open regalloc: the original keeps the bit vector in ecx across SbvFreeList (a callee known not to write ecx, whole-program knowledge); we reload it from memory; the rare free path and the unlink loop are also placed differently
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int removeFromList)
{
    unsigned regno = sym->globalRegno;

    if (sym->livebv) {
        SbvFreeList(sym->livebv);
        BvFreePbv(sym->livebv);
    }
    if (removeFromList && tls_da20)
        tls_da20 = RemoveFromList(sym, tls_da20);

    tagSYM **link = &tls_ca20[regno & 0x3ff];
    while (*link != 0) {
        if (*link == sym) {
            *link = sym->classNext;
            unsigned saved = sym->globalRegno;
            memset(sym, 0, sizeof(tagSYM));
            sym->classNext = tls_df20;
            tls_df20 = sym;
            sym->globalRegno = saved;
            return;
        }
        link = &(*link)->classNext;
    }
    assert(g_100277b0, 0x1b06);
}
