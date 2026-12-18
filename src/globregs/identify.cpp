// Which operands are candidates for global registers (globregs.obj).
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                                  // 0x00
    int GetIndex() const;
};

struct tagSYMINFO {
    char field_0[4];
    int field_4;                                    // 0x04
};

struct tagOPSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYMINFO *info;                               // 0x0c
    char field_10[8];
    int field_18;                                   // 0x18
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[2];
    TupleType type;                                 // 0x10
    char field_14[8];
    unsigned flags2;                                // 0x1c
    Tuple *first;                                   // 0x20
    tagOPSYM *sym;                                  // 0x24
    void *field_28;                                 // 0x28
    char field_2c[4];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[4];
    unsigned flags3;                                // 0x3c

    static void __fastcall SetKind(Tuple *t, unsigned char kind);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct tagBLOCKS {
    tagBLOCK *head;
};

struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;                              // 0x08
};

// The thread's block of compiler state (only what this function reads).
struct tagTHREADSTATE {
    char pad_0[0xdcf4];
    int field_dcf4;                                 // 0xdcf4
    char pad_dcf8[0xdf34 - 0xdcf8];
    char noreg[0xc];                                // 0xdf34: the dummy global register
    void *field_df40;                               // 0xdf40: points at it
    char pad_df44[0x123f4 - 0xdf44];
    int field_123f4;                                // 0x123f4
};
extern __declspec(thread) tagTHREADSTATE tls_0;

unsigned char __fastcall TyMdCanEnReg(TupleType type);
extern int g_10002820[];
extern int FWvmSafe;

// @ 0x100de7e0 open regalloc: same walk and tests; the original keeps the tuple in edi, the operand in esi and the symbol in ebx with only the thread block and the pass count spilled, ours holds the tuple in ebx and spills the symbol and the dummy register's address as well; the loop top is also placed after the next-link in the original
void __fastcall GrgIdentifyCandidates(tagFUNC *func)
{
    tagTHREADSTATE *ts = &tls_0;
    ts->field_df40 = ts->noreg;
    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x577 && (t->flags3 & 2))
            continue;
        int pass = 0;
        Tuple *op = t->src;
        for (;;) {
            if (!op) {
                if (pass++ != 0)
                    break;
                op = t->dst;
                if (!op)
                    break;
                continue;
            }
            if (op->kind == 2 && !(t->kind == 0xe && op == t->src) && !(op->flags2 & 0x100)) {
                tagOPSYM *sym = op->sym;
                if (sym->info->field_4 != 0 || (sym->kind == 3 && sym->field_18 == 0)) {
                    int index = op->type.GetIndex();
                    if ((TyMdCanEnReg(op->type) == 1 || g_10002820[index] != 0)
                        && sym->kind != 0xa && !ts->field_123f4 && ts->field_dcf4 && !FWvmSafe) {
                        Tuple::SetKind(op, 1);
                        op->opcode = 0x4fb;
                        op->field_28 = ts->noreg;
                    }
                }
            }
            op = op->next;
        }
    }
}
