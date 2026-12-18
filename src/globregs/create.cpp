// Creating the global registers: rebuild the per-symbol data and the lists of new globals.
struct tagSYM;
struct tagBV;

struct tagTHREADSTATE {
    char pad_0[0xdf00];
    void *regSets[0x32];                        // 0xdf00: a bit vector per register class
    char pad_e098[0xe098 - 0xdf64];
    void *regList[0x32];                        // 0xe098: the list of globals by register
    char pad_e198[0x1073c - 0xe198];
    int field_1073c;                            // 0x1073c
    char pad_10740[0x11534 - 0x10740];
    void *field_11534;                          // 0x11534
};
extern __declspec(thread) int tls_index;
extern __declspec(thread) tagTHREADSTATE tls_0;

extern int RegClass[];
void __fastcall ColRemoveGlobregFromHashTable(void *sym);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym, tagSYM *dummy);
unsigned __fastcall SbvNext(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);

struct GlobregInfo {
    char pad_0[0x38];
    void *sym;                                  // 0x38
};

struct SymInfo {
    char pad_0[8];
    int kind;                                   // 0x08
    void *field_c;                              // 0x0c
    char pad_10[4];
    int field_14;                               // 0x14
    char pad_18[8];
    void *field_20;                             // 0x20
};

struct Sym {
    char pad_0[4];
    Sym *next;                                  // 0x04
    SymInfo *info;                              // 0x08
};

struct GlobregRecord {
    char pad_0[0xc];
    void *next;                                 // 0x0c
    char pad_10[0x28];
    tagSYM *sym;                                // 0x38
};

struct GlobregList {
    void *field_0;
    void *field_4;                              // the end of the array
    GlobregRecord *first;                       // 0x10
};

// @ 0x100e18c0 open regalloc: the original walks the register arrays in eax and keeps the current symbol in ebx, spilling the table cursor; this build uses esi for the cursor and reloads the symbol
void __fastcall CreateGlobregs(tagSYM **result)
{
    tagTHREADSTATE *ts = &tls_0;

    // Discard the old global registers, one per register array entry.
    for (int i = 0xdf98; i < 0xe098; i += 8) {
        Sym *sym = *(Sym **)((char *)ts + i + 8);
        while (sym) {
            if (ts->field_1073c != 2 || *(unsigned char *)((char *)sym + 8) == 0xd) {
                SymInfo *info = *(SymInfo **)((char *)sym + 4);
                if (info->field_14 < 1) {
                    void *reg = info->field_c;
                    int index = (*(int **)reg)[0] >> 12 & 0x1f;
                    ColRemoveGlobregFromHashTable(reg);
                    SbvClrBit((tagBV *)((char *)ts + RegClass[index] * 4 + 0xdf00),
                              *(unsigned long *)((char *)reg + 0x20));
                    sym = sym->next;
                    continue;
                }
            }
            sym = sym->next;
        }
    }

    GlobregList *list = (GlobregList *)ts->field_11534;
    GlobregRecord *rec = list->first;
    while (rec) {
        GlobregRecord *end = (GlobregRecord *)((char *)rec + 0x64);
        while (rec != end) {
            tagSYM *sym = rec->sym;
            if (sym && *(void **)((char *)sym + 0xc)) {
                tagSYM *glob = GrgNewGlobreg(sym, *(tagSYM **)((char *)ts + 0xdf34));
                tagBV *bv = *(tagBV **)((char *)((GlobregInfo *)sym + 1) + 4);
                unsigned bit = SbvNext(bv);
                while (bit != (unsigned)-1) {
                    result[bit] = glob;
                    bit = SbvNext(bv);
                }
                void *head = *(void **)((char *)bv + 4);
                if (head) {
                    SbvFreeList((tagBV *)head);
                }
            }
            rec = (GlobregRecord *)((char *)rec + 0x64);
        }
        break;
    }
}
