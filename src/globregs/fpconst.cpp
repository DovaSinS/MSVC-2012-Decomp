// Replace floating point constant loads with integer constants where possible (globregs.obj).
struct tagBV;
struct Tup;
struct tagFUNC;
struct tagSYM;
struct tagYMMVALTYPE { char opaque; };

int __fastcall MscIsFloatOrVectorConstant(Tup *t, tagYMMVALTYPE *out);
Tup *__fastcall FindUse(Tup *t, Tup **use);
Tup *__fastcall MakeIntConst(long long value, Tup *before);
Tup *__fastcall MakeUnary(int opcode, Tup *arg, void *a, Tup *before);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, Tup *t);
void __fastcall Remove(Tup *t);

struct Tup {
    void *vtable;                               // 0
    Tup *next;                                  // 4
    int opcode;                                 // 8
    unsigned char kind;                         // 0xc
    unsigned char flags;                        // 0xd
    char pad_e[0xe];
    Tup *field_1c;
    Tup *field_20;
    void *field_24;
    Tup *field_28;
    void *field_2c;
    Tup *src;                                   // 0x30
    Tup *field_30;                              // 0x30
    Tup *dst;                                   // 0x34
    char pad_38[0x10];
    void *field_48;
};

struct TupList {
    Tup *first;                                 // 0
    Tup *end;                                   // 4
};

struct FnBlocks {
    TupList *list;                              // 0
    void *field_4;                              // 4
};

struct tagFUNC {
    char pad_0[8];
    FnBlocks *blocks;                           // 8
};

struct tagSYM {
    char pad_0[0xc];
    unsigned char kind;                         // 0xc
    char pad_d[0x17];
    void *field_24;                             // 0x24
    Tup *field_30;
    Tup *field_34;
};

// @ 0x1016ad10 open regalloc: same traversal and calls, but the original keeps the tuple cursor in esi and the end marker in ebx with a security cookie frame; ours uses a different frame and registers
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *fn)
{
    Tup *end = (Tup *)fn->blocks->field_4;
    Tup *it = fn->blocks->list->first;
    tagYMMVALTYPE value;
    while (it != end) {
        Tup *next = it->next;
        Tup *use = 0;
        if (it->opcode == 0x159) {
            if (MscIsFloatOrVectorConstant((Tup *)it->field_30, &value)) {
                Tup *dst = it->dst;
                if (dst && dst->kind == 1) {
                    if (((tagSYM *)dst)->field_24 && ((Tup *)((tagSYM *)dst)->field_24)->opcode) {
                        Tup *found = FindUse(it, &use);
                        if (found && found->opcode == 0x159) {
                            Tup *c = MakeIntConst(0, it);
                            Tup *unary = MakeUnary(0x13b, it, (void *)1, c);
                            tagSYM *eq = SymMakeEquiv(0, unary);
                            ((tagSYM *)unary->dst)->field_24 = eq;
                            ((tagSYM *)unary->dst)->field_30 = (Tup *)0x103e7938;
                            Remove(it);
                            if (!use)
                                next = unary->next;
                            else
                                Remove(use);
                        }
                    }
                }
            }
        }
        it = next;
    }
}
