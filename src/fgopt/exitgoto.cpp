// FgPretendToRemoveExitGoto (fgopt.obj).
class Tuple {
public:
    void *vtable;                 // 0
    Tuple *next;                  // 4
    int opcode;                   // 8
    unsigned char kind;           // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int type;                     // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    void *block;                  // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;
    int field_24;                 // 0x24
    void *reg;                    // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;                 // 0x38
    int field_3c;                 // 0x3c
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;                 // 0x50

    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static void RemoveCaseList(Tuple *t);
};

struct tagSYM_FG { int field_0; int field_4; };
struct tagBLOCK_FG { int field_0; int field_4; int field_8; };
struct CaseListNode {
    int field_0;
    CaseListNode *next;
    int field_8;
    int field_c;
    Tuple *tuple;                 // 0x10
};

unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

// @ 0x10049500 open layout: the rare blocks are in the cold area (160 of 208 bytes), not inline
// The original's rare blocks are moved to the cold area (160 of 208 bytes); our
// ordinary build keeps them inline. The compiler also strength-reduces the range test and
// uses different registers (bl/edx vs dl/eax). The control flow and conditions match.
int __fastcall FgPretendToRemoveExitGoto(Tuple *t)
{
    Tuple *prev;
    for (;;) {
        prev = Tuple::FindPrevLabelOrInstr(t);
        if (!prev)
            return 0;
        if (prev->kind == 0x14) {
            if (prev->opcode != 0x58f || ((tagSYM_FG *)prev->reg)->field_4 != 5)
                break;
            t = prev;
            continue;
        }
        break;
    }
    if (prev->kind != 0x1a)
        return 0;

    for (CaseListNode *p = (CaseListNode *)prev->src; p; p = p->next) {
        Tuple *c = p->tuple;
        unsigned char kind = c->kind;
        unsigned op = c->opcode;
        if (kind != 0x11 || c->field_3c != 0 || op == 0x54d ||
            (op > 0x5bb && op != 0x627 && op != 0x63f &&
             op != 0x6ae && op != 0x6af && op < 0x71d)) {
            if (kind == 0x13)
                *(unsigned char *)&c->field_50 |= 2;
            else if (kind == 0x1d && ((tagBLOCK_FG *)c->block)->field_8 != 0x551)
                Tuple::RemoveCaseList(c);
        }
    }
    return FgCanRemoveLabel(prev);
}
