// Removing a jump whose target is the next instruction.
class Tuple;
struct T30 { char pad[0x24]; char field_24[0x40]; };
struct T2c { char pad[0x3f]; int field_3f; };
class Tuple {
public:
    char pad0[4];
    Tuple *next;                // +4
    int opcode;                 // +8
    unsigned char kind;         // +0xc
    unsigned char flags;        // +0xd
    char pad_e[0x1e];
    T2c *field_2c;              // +0x2c
    T30 *field_30;              // +0x30
    char pad34[8];
    int field_3c;               // +0x3c
    static void __fastcall Remove(Tuple *);
};
extern __declspec(thread) int tls_1073c;
void __fastcall FgRemoveBranch(Tuple *);
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);
extern void *g_1001d518;

static bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x100b33f0 open other: the full body is here; the PGO block order and the two cold cleanup chains have not been reproduced byte-exactly
int __fastcall FgRemoveJumpToNextInstr(Tuple *t, Tuple **out)
{
    if (t->flags & 8)
        return 0;
    Tuple *s = t->next;
    if (!s)
        return 0;
    bool changed = false;
    while (s) {
        if (s->opcode == 0x54e || s->opcode == 0x54c) {
            changed = true;
        } else if (s->flags & 1) {
            return 0;
        } else {
            unsigned char k = s->kind;
            if (k == 0x16) {
                if (*(Tuple **)((char *)s->field_30 + 0x24 + 0x37) == s) {
                    if (tls_1073c != 0) {
                        FgRemoveBranch(t);
                        return changed ? 1 : 0;
                    }
                    FgRemoveBranch(t);
                    return 1;
                }
            }
            if (k == 0x1a) {
                if (s->opcode == 0x59f)
                    return 0;
            }
        }
        if (t->field_3c == 0 && t->opcode != 0x54d && IsBranchOpcode((unsigned)t->opcode)) {
            PogoTupCondToUncondBranch(t, 0);
        }
        Tuple *p = *out;
        if (p == s) {
            *out = s->next;
            Tuple::Remove(s);
        }
        Tuple *prev = s;
        s = s->next;
        if (prev == s)
            return changed ? 1 : 0;
    }
    return changed ? 1 : 0;
}
