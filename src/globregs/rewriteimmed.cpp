// Turn an immediate operand into a reference to a global register (globregs.obj).
class Tuple;
struct tagBV;

struct tagSYM {
    char pad_0[0xc];
    unsigned char kind;                         // 0xc
    char pad_d[0x2b];
};

unsigned long __fastcall GrgImmedTupleHash(Tuple *t);
void __fastcall GrgAddToImmedHashTable(Tuple *t);
Tuple *__fastcall MakeReg(int opcode, Tuple *arg, void *sym);
Tuple *__fastcall Copy(Tuple *t);
void __fastcall Free(Tuple *t);
Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *old, Tuple *replacement);
int __fastcall get_kind(Tuple *t);
void __fastcall MscRestrictAlign(unsigned long *value);
char *__fastcall getmem(unsigned int size, unsigned int count);
Tuple *__fastcall GrgNewGlobreg(void);

class Tuple {
public:
    void *vtable;                               // 0
    Tuple *next;                                  // 4
    int opcode;                                 // 8
    unsigned char kind;                         // 0xc
    unsigned char flags;                        // 0xd
    char pad_e[0xe];
    Tuple *field_1c;
    Tuple *field_20;
    unsigned short field_24_lo;                 // 0x24
    char pad_26[2];
    Tuple *field_28;                              // 0x28
    void *field_2c;                             // 0x2c
    Tuple *src;                                   // 0x30
    Tuple *dst;                                   // 0x34
    char pad_38[4];
    void *field_3c;
    char pad_40[0x10];
    void *field_50;
};

struct ImmedEntry {
    ImmedEntry *next;                           // 0
    Tuple *tuple;                                 // 4
};

struct ThreadStateA0 {
    char pad_0[0xdfa0];
    ImmedEntry *table[1];                       // 0xdfa0
};
extern __declspec(thread) ThreadStateA0 tls_a0;

struct CountBuf {
    unsigned long value;                        // 0
};

// @ 0x10188c00 open regalloc: the lookup, reuse and create paths follow the original, but the original keeps the new tuple in esi and the hash chain in edx; ours picks different registers and spills an extra local
Tuple *__fastcall GrgRewriteImmedAsReg(Tuple *first, Tuple *second, unsigned long *count)
{
    unsigned long hash = GrgImmedTupleHash(second);
    ImmedEntry *entry = tls_a0.table[hash];
    int kind = (int)second->kind;
    while (entry) {
        Tuple *candidate = entry->tuple;
        Tuple *sym = (Tuple *)candidate->field_2c;
        if (sym && sym->kind == (unsigned char)kind && get_kind(second) == 7 &&
            sym->field_28 == second->field_28 && sym->field_2c == second->field_2c) {
            candidate->flags |= 0x10;
            unsigned short a = *(unsigned short *)candidate & 0xfff;
            unsigned short b = *(unsigned short *)second & 0xfff;
            if (a < b) {
                Tuple *reg = MakeReg(0x4fb, second, (void *)((char *)&tls_a0 + 0xdf34));
                Tuple *result = ReplaceAndUnlinkSrc(first, reg);
                Free(second);
                return result;
            }
        }
        entry = entry->next;
    }

    Tuple *made = (Tuple *)getmem(0x64, 1);
    made->kind = 0xd;
    made->field_24_lo = *(unsigned short *)second;
    made->field_2c = Copy(second);
    made->field_1c = made;
    made->opcode = 8;
    made->field_3c = getmem(0x18, 0xf);
    *(unsigned long *)made->field_3c = *count;
    ++*count;
    GrgAddToImmedHashTable(made);
    tagSYM *sym = (tagSYM *)GrgNewGlobreg();
    *(tagSYM **)made->field_3c = sym;
    sym->kind = 0;
    unsigned long align = *(unsigned short *)made;
    MscRestrictAlign(&align);
    made->flags = 0;
    *(unsigned char *)((char *)made + 0x30) = (unsigned char)align;

    Tuple *reg2 = MakeReg(0x4fb, second, made);
    Tuple *result2 = ReplaceAndUnlinkSrc(first, reg2);
    Free(second);
    return result2;
}
