// Adjusting a jump to the exit goto in the fg DAG.
struct tagREGION;
class Tuple;
#pragma pack(1)
struct S4 { char pad[4]; Tuple *field_4; };
struct S37 { char pad[0x37]; S4 *field_37; };
struct S24 { char pad[0x24]; S37 *field_24; };
struct SCount { char pad[4]; int field_4; };
#pragma pack()

class Tuple {
public:
    void *vtable;        // +0
    Tuple *next;         // +4
    int opcode;          // +8
    unsigned char kind;  // +0xc
    unsigned char flags; // +0xd
    char pad_e[0xa];
    Tuple *field_18;     // +0x18
    Tuple *field_1c;     // +0x1c
    char pad20[8];
    SCount *field_28;    // +0x28
    char pad2c[4];
    S24 *field_30;       // +0x30
    char pad34[8];
    int field_3c;        // +0x3c
    // ...
    static Tuple *__fastcall FindNextInstr(Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static tagREGION *__fastcall GetRegion(Tuple *);
    void __fastcall set_region(tagREGION *);
    static void __fastcall Remove(Tuple *, int);
    static Tuple *__fastcall Copy(Tuple *, int);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};
extern __declspec(thread) int tls_1073c;
void __fastcall PogoTupCondToUncondBranch(Tuple *, int);
void __fastcall FgRemoveBranch(Tuple *);

// @ 0x100b3fc0 open other: the full body is here, but the PGO loop shape and the separate opcode comparisons have not been reproduced byte-exactly
int __fastcall FgAdjustJumpToExitGoto(Tuple *t)
{
    int zero = 0;
    Tuple *s = ((S24 *)t->field_30)->field_24->field_37->field_4;
    while (s) {
        if (!(s->flags & 1)) {
            s = s->next;
            continue;
        }
        if (s->kind == 0x14 && s->opcode == 0x58f && s->field_28->field_4 == 5)
            s = Tuple::FindNextInstr(s);
        if (!s)
            return 0;
        if (s->opcode == 0x54e || s->opcode == 0x54c) {
            if (t->kind == 0x11) {
                if (t->field_3c != zero) {
                    if (s->opcode != 0x54c)
                        return 0;
                    Tuple *copy = Tuple::Copy(s, zero);
                    Tuple::InsertBefore(t, copy);
                    Tuple::MakeBranch(0x54c, 0, (Tuple *)((S24 *)s->field_30)->field_24->field_37,
                                      0, 0, Tuple::InsertBefore, t);
                    return 1;
                }
                unsigned long op = (unsigned long)t->opcode;
                bool bad_range = op == 0x54d || op <= 0x5bb || op >= 0x71d ||
                                 op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
                if (!bad_range) {
                    if (tls_1073c == zero) {
                        Tuple *br = Tuple::MakeBranch(0x54e, 0, (Tuple *)((S24 *)s->field_30)->field_24->field_37,
                                                      0, 0, Tuple::InsertBefore, t);
                        tagREGION *r = Tuple::GetRegion(br);
                        t->field_18->set_region(r);
                        Tuple::Remove(t, zero);
                        return 1;
                    }
                    PogoTupCondToUncondBranch(t, zero);
                    FgRemoveBranch(t);
                    if (s->opcode != 0x54c)
                        return 0;
                    Tuple *copy = Tuple::Copy(s, zero);
                    Tuple::InsertBefore(t, copy);
                    Tuple::MakeBranch(0x54c, 0, (Tuple *)((S24 *)s->field_30)->field_24->field_37,
                                      0, 0, Tuple::InsertBefore, t);
                    return 1;
                }
                if (((SCount *)t->field_1c)->field_4 != 5)
                    return 0;
            }
        }
        return 0;
    }
}
