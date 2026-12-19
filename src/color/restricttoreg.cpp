// RestrictToReg: keep only one preferred register for a symbol.
// Self-contained copy of the old allocator's structures (src/color/color.h).

struct tagBV;
struct tagSYM;
struct tagPref;

struct tagSYM {
    tagSYM *next;                                       // 0x00
    tagSYM *def;                                        // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned short field_a;                             // 0x0a
    void *interf;                                       // 0x0c
    int start;                                          // 0x10
    tagSYM *phys;                                       // 0x14
    tagSYM *nextList;                                   // 0x18
    tagSYM *prevList;                                   // 0x1c
    unsigned globalRegno;                               // 0x20
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    tagSYM *symList;                                    // 0x2c
    tagSYM *symListEnd;                                 // 0x30
    tagSYM *classNext;                                  // 0x34
    int field_38;                                       // 0x38
    tagPref *prefs;                                     // 0x3c
    tagBV *bv40;                                        // 0x40
    int benefit;                                        // 0x44
};

struct tagPref {
    tagPref *next;                                      // 0x00
    tagSYM *sym;                                        // 0x04
    int count;                                          // 0x08
};

int __fastcall CmdLoadCost(tagSYM *sym);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101baec0 exact
int __fastcall RestrictToReg(tagSYM *sym)
{
    if (CmdLoadCost(sym->def) + sym->benefit > 0) {
        tagSYM *best = 0;
        tagPref *p = sym->prefs;
        if (!p)
            return 0;
        int bv = sym->field_24;
        int bestCount = 0;
        do {
            tagSYM *ps = p->sym;
            unsigned long reg = ps->globalRegno;
            if (SbvTestBit((tagBV *)bv, reg)) {
                if (!best || p->count > bestCount) {
                    best = p->sym;
                    bestCount = p->count;
                }
            }
            p = p->next;
        } while (p);
        if (best) {
            SbvFreeList((tagBV *)sym->field_24);
            SbvSetBit((tagBV *)sym->field_24, best->globalRegno);
            sym->benefit = 1;
            return 1;
        }
    }
    return 0;
}
