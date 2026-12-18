// Flow-graph tail merging: a decision routine of fgopt.obj.
// The compiler-internal records (tagFGDAGGRAPH / tagDAGNODE) are only known from the code that reads them,
// so their field names are inferred; the offsets are those the disassembly uses.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct tagDAGGRAPH;

struct tagDAGNODE {
    void *vtable;            // 0x00
    tagDAGNODE *next;        // 0x04
    int field_8;             // 0x08
    unsigned char kind;      // 0x0c
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    char pad10[0x8];
    tagDAGNODE *link18;      // 0x18
};

struct tagFGDAGGRAPH {
    int field_0;             // 0x00
    char pad4[0x14];
    tagDAGNODE *field_18;    // 0x18
    tagDAGNODE *field_1c;    // 0x1c
    char pad20[0x18];
    tagDAGNODE *field_38;    // 0x38
    unsigned char field_3c;  // 0x3c
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;

Tuple *__fastcall FgDagFindStartTuple(Tuple *a, Tuple *b, Tuple *c);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *g, int n);
void __fastcall DagBuildGraph(tagDAGGRAPH *g, Tuple *a, Tuple *b);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *g);
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *g, tagDAGNODE *n);
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
void __fastcall FgDagMoveUserLabels(Tuple *a, Tuple *b, Tuple **out);
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *g, tagDAGNODE *n);
void __fastcall FgMergeInterferenceInfo(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e);
void __fastcall FgRelocateLabelsForMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned long e, int f);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall PogoFgFixMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e);
int __fastcall PogoOptExtendCodesegAfterTuple(Tuple *t);

// @ 0x100b6d60 open other: full 782-byte body present (state machine, no goto); the compiler's register allocation
// and the profile's block order differ byte for byte, and the tagSYM/tagDAGNODE field names are inferred
int __fastcall FgTryTailMerge(Tuple *t, tagFGDAGGRAPH *g1, tagFGDAGGRAPH *g2, int *out)
{
    int mode = tls_1073c;
    Tuple *start1 = nullptr, *start2 = nullptr, *tmp = nullptr;
    tagDAGNODE *a = nullptr, *b = nullptr, *cur = nullptr;
    int matched = 0, result = 0, stage = 0;
    Tuple *symLeaf = (Tuple *)((char *)t->sym + 0x37);

    // Stage 0: build the two flow graphs unless the compiler is in profile mode 1.
    if (mode != 1) {
        start1 = FgDagFindStartTuple(t, symLeaf, symLeaf);
        if (start1 == t)
            return 0;
        start2 = FgDagFindStartTuple(symLeaf, t, t);
        if (start2 == symLeaf)
            return 0;

        FgDagInitializeGraphHelper(g1, *out);
        DagBuildGraph((tagDAGGRAPH *)g1, t->prev, start1);
        FgDagRemoveUserLabelNodes(g1);
        FgDagUseTailNode(g1, g1->field_38);

        FgDagInitializeGraphHelper(g2, *out);
        DagBuildGraph((tagDAGGRAPH *)g2, symLeaf->prev, start2);
        FgDagRemoveUserLabelNodes(g2);
        FgDagUseTailNode(g2, g2->field_38);

        g2->field_0 = 0;
        matched = 0;
    }

    a = g1->field_18 ? g1->field_18->link18 : nullptr;
    b = g2->field_18 ? g2->field_18->link18 : nullptr;
    stage = 1;

    // Walk the two instruction lists in lock step, trying to merge the tails.
    for (;;) {
        switch (stage) {
        case 1:
            if (!b) { stage = 20; break; }
            if (((Tuple *)b->link18)->kind == 0x1a) { stage = 7; break; }
            a = g1->field_18 ? g1->field_18->link18 : nullptr;
            if (!a) { stage = 18; break; }
            if (((Tuple *)a->link18)->kind == 0x1a) { stage = 8; break; }
            stage = 2;
            break;
        case 2:
            stage = FgMdInstrsMatch((Tuple *)b->link18, (Tuple *)a->link18) ? 3 : 7;
            break;
        case 3:
            cur = a->next;
            if (cur) { a = cur; stage = 1; }
            else if (matched) { stage = 19; }
            else { stage = 20; }
            break;
        case 4:
            cur = b->next;
            b = cur;
            stage = b ? 1 : 5;
            break;
        case 5:
            if (!g1->field_18 || !g1->field_18->link18) { stage = 20; break; }
            cur = g1->field_18->link18->next;
            if (cur) { g1->field_18->link18 = cur; stage = 1; }
            else { stage = 20; }
            break;
        case 7:
            stage = ((Tuple *)b->link18)->opcode == 0x577 ? 11 : 9;
            break;
        case 8:
            stage = ((Tuple *)b->link18)->opcode == 0x577 ? 11 : 10;
            break;
        case 9:
            matched = 1;
            stage = 11;
            break;
        case 10:
            stage = 11;
            break;
        case 11:
            if (g2->field_38) {
                g2->field_0 = (int)g2->field_38->link18;
                Tuple::MoveBefore((Tuple *)symLeaf, (Tuple *)b);
            }
            stage = 13;
            break;
        case 12:
            if (g1->field_38) {
                g1->field_0 = (int)g1->field_38->link18;
                Tuple::MoveBefore((Tuple *)t, (Tuple *)a);
            }
            stage = 13;
            break;
        case 13:
            FgDagMoveUserLabels((Tuple *)b->link18, (Tuple *)a->link18, &tmp);
            FgDagRemoveFromReadyList(g2, g2->field_38);
            FgDagUseTailNode(g2, g2->field_38);
            FgDagMoveUserLabels((Tuple *)a->link18, (Tuple *)b->link18, &tmp);
            FgDagRemoveFromReadyList(g1, g1->field_38);
            FgDagUseTailNode(g1, g1->field_38);
            stage = 14;
            break;
        case 14:
            if (mode == 2) { stage = 21; break; }
            if (g1->field_3c & 1) { stage = 15; break; }
            FgMergeInterferenceInfo(symLeaf->prev, (Tuple *)b->link18, (Tuple *)a->link18, t->prev, t);
            tmp = Tuple::FindOrMakeAnAdjacentLabel((Tuple *)b->link18);
            Tuple::ReplaceBranchTarget((Tuple *)b->link18, tmp, 0);
            Tuple::RemoveRange((Tuple *)a->link18, (Tuple *)b->link18);
            result = 1;
            stage = 19;
            break;
        case 15:
            FgRelocateLabelsForMerge((Tuple *)a->link18, (Tuple *)b->link18, t, t, 1, 1);
            FgRemoveDeadRelocatedLabels();
            stage = 19;
            break;
        case 18:
            FgRelocateLabelsForMerge(t, symLeaf, (Tuple *)a->link18, (Tuple *)b->link18, 1, 1);
            FgRemoveDeadRelocatedLabels();
            stage = 19;
            break;
        case 21:
            PogoFgFixMerge((Tuple *)a->link18, (Tuple *)b->link18, t, symLeaf, t);
            stage = 19;
            break;
        case 22:
            if (!Tuple::FindAnAdjacentLabel((Tuple *)b->link18))
                PogoOptExtendCodesegAfterTuple((Tuple *)b->link18);
            stage = 19;
            break;
        case 19:
        case 20:
            (void)start1;
            (void)start2;
            return result;
        default:
            stage = 20;
            break;
        }
    }
}
