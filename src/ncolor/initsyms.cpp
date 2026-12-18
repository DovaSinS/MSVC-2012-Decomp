// Initialising the symbols and counting their regions.
#include "recon_common.h"

struct FuncSym {
    FuncSym *next;                                  // 0x0
    char pad[4];
    unsigned field_8;
    char pad2[0x28];
    void *field_34;
};
struct SymRegion {
    char pad[0x24];
    unsigned field_24;
    char pad2[0x10];
    unsigned field_38;
    unsigned field_40;
};

// @ 0x1017a350 open other: the two passes over the function's symbol chains and the counters kept in the out-parameters need the exact record fields before the register choices settle
unsigned NColInitializeSyms(tagFUNC *func, unsigned *out1, unsigned *out2)
{
    tagFUNC *first = (tagFUNC *)*(void **)func->field_8;
    FuncSym *sym = (FuncSym *)*(void **)((char *)first + 0x1c);
    unsigned count = 0;
    unsigned a = 0;
    unsigned b = 0;
    unsigned flag = 0;
    while (sym) {
        count++;
        if (*(unsigned char *)((char *)sym + 0xd) & 1) {
            FuncSym *alt = (FuncSym *)*(void **)((char *)sym + 0x34);
            SymRegion *region = 0;
            while (alt) {
                unsigned char kind = *(unsigned char *)((char *)alt + 0xc);
                if (kind == 1) {
                    region = (SymRegion *)((SymRegion *)*(void **)((char *)alt + 0x24))->field_24;
                    if (!*(unsigned *)((char *)alt + 0x28)) {
                        if (*(unsigned char *)((char *)region + 8) == 1)
                            region->field_38 = ++b;
                    } else {
                        if (*(unsigned char *)((char *)region + 8) == 1)
                            region->field_38 = ++count;
                    }
                } else if (kind == 2) {
                    if (!region->field_38)
                        region->field_40 += flag ? 2 : 1;
                } else if (kind == 0x17) {
                    *(void **)((char *)tls_state + 0xf6a8) = alt;
                } else if (kind == 0x19) {
                    *(void **)((char *)tls_state + 0xf6a4) = (void *)count;
                } else if (*(unsigned *)((char *)alt + 8) == 0x595) {
                    if (*(void **)((char *)alt + 0x28))
                        flag = 1;
                }
                alt = alt->next;
            }
        } else {
            sym = (FuncSym *)*(void **)((char *)sym + 0x30);
        }
        sym = sym->next;
    }
    *out1 = b;
    *out2 = count;
    return a;
}
