// Min/max statement creation in the vectoriser.
// build: ltcg
#include "vect.h"

struct CmmSsaEntry {
    unsigned int count;             // 0x00
    int field_4;                    // 0x04
    struct {
        int field_0;
        Tuple *def;                 // 0x04
    } *first;                       // 0x08
};

struct CmmEdge {
    CmmEdge *next;                  // 0x00
    int field_4;
    int field_8;
    int target_num;                 // 0x0c
};

struct CmmBlock {
    CmmBlock *next;                 // 0x00
    int field_4;
    int field_8;
    CmmEdge *succ;                  // 0x0c
    int field_10[6];
    int num;                        // 0x28
};

#pragma pack(push, 1)
struct CmmLabelSym {
    char pad[0x37];
    CmmBlock *block;                // 0x37
};
#pragma pack(pop)

struct CmmListNode {
    CmmListNode *next;              // 0x00
    int field_4;
    Tuple *tup;                     // 0x08
};

struct CmmListBucket {
    CmmListNode *head;              // 0x00
    int count;                      // 0x04
    char pad[0x18];
};

struct CmmLoopInfo {
    char pad_0[0x70];
    Tuple *outer;                   // 0x70
    char pad_74[0x30];
    char *data_a4;                  // 0xa4
};

struct CmmChainNodeA {
    char pad_0[8];
    CmmChainNodeA *next;            // 0x08
    char pad_c[0x20];
    unsigned char flag_2c;          // 0x2c
};

struct CmmChainNodeB {
    char pad_0[0x10];
    CmmChainNodeB *next;            // 0x10
    char pad_14[0x18];
    unsigned char flag_2c;          // 0x2c
};

struct CmmListsPair {
    CmmChainNodeA *listA;           // 0x00
    CmmChainNodeB *listB;           // 0x04
};

struct CmmSubOwner {
    char pad[0x10];
    CmmListsPair *pair;             // 0x10
};

struct CmmGraph;
struct CmmFunc {
    char pad[8];
    CmmGraph *graph;                // 0x08
};

struct CmmTls {
    char pad_0[0xdccc];
    CmmFunc *dccc;                  // 0xdccc
    char pad_1[0x114cc - 0xdcd0];
    CmmSsaEntry *ssa_114cc;         // 0x114cc
};
__declspec(thread) CmmTls cmm_tls;

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagFUNC;
struct tagBLOCK;
struct tagARC;

void __fastcall GrDeleteEdge(tagGRAPH *g, tagGRAPHEDGE *e);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *from, tagBLOCK *to);
void __fastcall MscQuestionRemoveBranch(QuestionInfo &q);
void __fastcall SduMoveTreeBefore(Tuple *a, Tuple *b);

// Minimal local declarations for the Tuple static methods not in src/include/tuple.h
// (Keep exact mangled names; declared separately via a helper class isn't possible if Tuple is included,
// so forward-declare matching static-method signatures? Actually check src/include/tuple.h first.)
static __forceinline void CmmFreeTuple(Tuple *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// @ 0x101ea2a0 open 76% frame: whole body in ltcg; original aligns esp (and esp,-8 / sub esp,0x14) and keeps t and tmp in edi and esi
void __fastcall VECT_CreateMinMaxStmt(Tuple *t, QuestionInfo &q, unsigned long op, Tuple *loopTuple)
{
    Tuple *src1 = Tuple::UnlinkSrc(t, t->src);
    Tuple *src2 = Tuple::UnlinkSrc(t, t->src);
    Tuple *tmp = Tuple::MakeTmpBinary(op, t->type, src1, src2, Tuple::InsertBefore, t);
    *(void **)((char *)tmp + 0x2c) = *(void **)((char *)t + 0x2c);

    Tuple *dstStmt = q.field_14;
    Tuple::Unlink(dstStmt);
    dstStmt->next = tmp->next;
    tmp->next = dstStmt;
    dstStmt->prev = tmp;
    dstStmt->next->prev = dstStmt;

    Tuple::ReplaceSrc(dstStmt, dstStmt->src, tmp->dst);

    Tuple *dstLeaf = dstStmt->dst;
    if (dstLeaf->kind == 6) {
        Tuple *sub = dstLeaf->src;
        if ((1 << sub->kind) & 6) {
            Tuple *def = *(Tuple **)((char *)sub->sym + 0x18);
            if (def)
                SduMoveTreeBefore(dstStmt, def);
        }
    }

    Tuple *u = q.field_18;
    if (u) {
        Tuple *ud = u->dst;
        Tuple *dd = dstStmt->dst;
        if (ud->kind == 6) {
            CmmSubOwner *owner = (CmmSubOwner *)ud->prev;
            if (owner && owner->pair) {
                for (CmmChainNodeA *n = owner->pair->listA; n; n = n->next) {
                    if (n->flag_2c)
                        break;
                    n->flag_2c = 1;
                }
            }
            if (owner && owner->pair) {
                for (CmmChainNodeB *n = owner->pair->listB; n; n = n->next) {
                    if (n->flag_2c)
                        break;
                    n->flag_2c = 1;
                }
            }
            Tuple *cur = loopTuple;
            CmmLoopInfo *li = (CmmLoopInfo *)cur->field_3c;
            while (li->outer) {
                cur = li->outer;
                li = (CmmLoopInfo *)cur->field_3c;
            }
            CmmListBucket *bkt = (CmmListBucket *)(li->data_a4 + 0x40);
            bool found = false;
            while (bkt->count && !found) {
                CmmListNode *prev = 0;
                for (CmmListNode *n = bkt->head; n; prev = n, n = n->next) {
                    if (n->tup == u) {
                        if (prev)
                            prev->next = n->next;
                        else
                            bkt->head = n->next;
                        found = true;
                        break;
                    }
                }
                bkt++;
            }
        } else if (ud->kind == 2 && (dd->field_14 & 3)) {
            unsigned int idx = dd->field_14 >> 2;
            CmmSsaEntry *ent = &cmm_tls.ssa_114cc[idx];
            Tuple *def = ent->count > 0 ? ent->first->def : tmp;
            Tuple::ReplaceDst(dstStmt, dd, Tuple::UnlinkDst(def, def->dst));
            dstStmt->dst->prev = dstStmt;
            Tuple::Remove(def, 0);
            CmmFreeTuple(t);
        }
    }

    Tuple *q0 = *(Tuple **)(q.field_0);
    tmp->field_28 = q0->field_28;
    q0->field_28 = 0;
    if (q0->kind == 0x11) {
        CmmBlock *blk = *(CmmBlock **)((char *)q0 + 0x2c);
        CmmBlock *tgt = ((CmmLabelSym *)q0->src->sym)->block;
        int tgtNum = tgt->num;
        CmmEdge *e = blk->succ;
        while (e && e->target_num != tgtNum)
            e = e->next;
        GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)e);
        Tuple *q4 = *(Tuple **)(q.field_0 + 4);
        if (q4) {
            CmmBlock *blk2 = *(CmmBlock **)((char *)q4 + 0x2c);
            CmmBlock *tgt2 = ((CmmLabelSym *)q4->src->sym)->block;
            int tgtNum2 = tgt2->num;
            CmmEdge *e2 = blk2->succ;
            while (e2 && e2->target_num != tgtNum2)
                e2 = e2->next;
            GrDeleteEdge((tagGRAPH *)cmm_tls.dccc->graph, (tagGRAPHEDGE *)e2);
            FgAddArc((tagFUNC *)cmm_tls.dccc, (tagBLOCK *)blk2, (tagBLOCK *)blk2->next);
        }
        MscQuestionRemoveBranch(q);
    } else {
        CmmFreeTuple(q0);
    }
}
