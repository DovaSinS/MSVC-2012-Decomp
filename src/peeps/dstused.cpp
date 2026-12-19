// Testing whether a destination is used in an address, SSA peepholes.
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned field_10;                              // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned field_1c;                              // 0x1c
    unsigned short line;
    unsigned short field_22;
    int field_24;                                   // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
};

// @ 0x100e8610 open regalloc: the original keeps the loop pointer in esi and the symbol in edx across FindSrcSym (whole-program knowledge that the callee preserves edx); the build spills the symbol into edi and adds push/pop edi (49 vs 47 bytes). With FindSrcSym's body in a `// build: ltcg` file, one that uses ecx as a scratch and leaves edx, the registers are the original's; the loop rotation and the branchless 0x80 test that are left both turn with a replayed profile (c2force `counts`, not a line the project counts)
int __fastcall PpDstUsedInAddr(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->dst->field_24;
    Tuple *p = t->next;
    for (;;) {
        if (!(p->flags & 1))
            return 0;
        Tuple *u = Tuple::FindSrcSym(p, sym);
        if (!u) {
            p = p->next;
            continue;
        }
        if (u->field_1c & 0x80)
            return 1;
        return 0;
    }
}
