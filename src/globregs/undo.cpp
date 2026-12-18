// Undoing a global-register candidate: remove the register uses a candidate added.
struct tagSYM;
class Tuple;

// The per-symbol record of the global registers that refer to it (globregs.obj).
struct tagGRINFO {
    char pad_0[8];
    int useCount;                               // 0x08
    char pad_c[8];
    Tuple *firstUse;                            // 0x10
};

struct tagFUNC {
    char pad_0[0x48];
    int lineBase;                               // 0x48
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                         // 0x08
    unsigned char field_9;
    unsigned char field_a;                      // 0x0a
    char pad_b;
    void *field_c;                              // 0x0c
    char pad_10[8];
    int field_18;                               // 0x18
    char pad_1c[0x1c];
    tagGRINFO *regInfo;                         // 0x38
    void *field_3c;                             // 0x3c
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d
    char pad_e[0xe];
    unsigned flags2;                            // 0x1c
    unsigned short line;                        // 0x20
    char pad_22[2];
    tagSYM *sym;                                // 0x24
    Tuple *reg;                                 // 0x28
    char pad_2c[4];
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple * __fastcall ChangeToSym(Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned short tls_dcbc;
extern __declspec(thread) int tls_dcb0;

enum { KIND_REG = 1, KIND_INT_CONST = 2 };

int __fastcall CanRemoveDeadDef(Tuple *);
void __fastcall LoLegalize(Tuple *);
Tuple * __fastcall MscFixUpAlignmentAndSizeMismatch(Tuple *);
void __fastcall GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);

// @ 0x100ce260 open regalloc: the original keeps the per-symbol info in eax, the block in edi and the operand in esi, with func only spilled at [ebp-4]; this build keeps func in edx and the info in ecx and pushes one more register
void __fastcall UndoRegCandidate(tagFUNC *func, tagSYM *sym, Tuple *limit)
{
    tagGRINFO *info = sym->regInfo;
    Tuple *block = info->firstUse;
    Tuple *op = block->dst;

    if (block->opcode == 0x518) {
        // The candidate's uses are a chain of tuples, not one tuple's operand list.
        Tuple *b = block;
        Tuple *t = block->next;
        while (t && t != limit) {
            op = t->src;
            while (op) {
                if (op->kind == KIND_REG && op->sym == sym)
                    break;
                Tuple *r = op->reg;
                if (r && r->kind == KIND_INT_CONST && op->sym->field_3c == sym)
                    break;
                op = op->next;
            }
            if (op)
                break;
            t = t->next;
        }
        if (t == limit) {
            op = 0;
        } else {
            Tuple::Remove(b, 0);
        }
    }

    for (;;) {
        if (!op) {
            if (!sym->field_18 && !((int *)sym->field_c)[4] && !op->next
                && !(sym->field_a & 2) && CanRemoveDeadDef(block)) {
                Tuple::Remove(block, 0);
                return;
            }
            if (!op)
                return;
        } else if (op->kind == KIND_REG) {
            if (op->sym == sym) {
                if (!(op->flags2 & 0xf)) {
                    --info->useCount;
                    if (sym->kind == 3) {
                        LoLegalize(block);
                        op = op->next;
                        continue;
                    }
                    tls_dcbc = block->line;
                    if (block->line)
                        tls_dcb0 = block->line + func->lineBase;
                    if (sym->kind != 0xd) {
                        Tuple::ChangeToSym(op);
                        if (!(op->flags2 & 0x80)) {
                            LoLegalize(block);
                            MscFixUpAlignmentAndSizeMismatch(block);
                            return;
                        }
                    }
                    op = op->next;
                    continue;
                }
                op = op->next;
                continue;
            }
            Tuple *r = op->reg;
            if (r && r->kind == KIND_INT_CONST && op->sym->field_3c == sym) {
                if (!sym->field_18 && !((int *)sym->field_c)[4] && op == block->dst
                    && !op->next && !(sym->field_a & 2) && CanRemoveDeadDef(block)) {
                    Tuple::Remove(block, 0);
                    return;
                }
                op = op->next;
                continue;
            }
        }
        GrgChangeRegToImmed(block, op, sym);
        op = op->next;
    }
}
