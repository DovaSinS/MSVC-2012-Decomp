// Collecting the comparison information for parameters at inlined call sites.
// InlCollectBlockCmpInfo walks the tuples of a block, builds tagPARAMCMP records for the
// comparisons it finds, and recurses into the blocks of the operands.
#include "tuple.h"

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
struct tagPARAMCMPLIST;

struct tagBV {
    int words;
    unsigned *bits;
};
struct FBVNEXTPOS {
    int field_0;
    int field_4;
    char pad[4];
};

// The comparison table is declared as an array of unknown bound (PAY0A@UtagPARAMCMP@@),
// so mirror that with an array typedef.  The record is 0x37 bytes and has unaligned members.
#pragma pack(push, 1)
struct tagPARAMCMP {
    int field_0;                 // first tuple of the comparison
    void *field_4;               // the block reached through the comparison
    char pad8[0x18 - 0x8];
    unsigned char cc_18;         // condition code of the comparison
    unsigned char flags_19;      // accumulated flag bits
    unsigned char param_1a;      // parameter number
    int field_1b;                // -1 or an index
    int field_1f;
    int field_23;
    unsigned short field_27;
    unsigned short field_29;
    unsigned short field_2b;
    unsigned short field_2d;
    unsigned short field_2f;
    unsigned short field_31;
    void *field_33;
};
#pragma pack(pop)
typedef tagPARAMCMP CMPARR[];

// The block layout this function uses: only the fields it reads are named.
struct InlBlock {
    char pad0[0x18];
    int flags_18;
    Tuple *marker_1c;
    Tuple *last_20;
    char pad24[0x80];
    tagBV *bv_a4;
    char pada8[0x10];
    int number_b8;
    unsigned short field_be;
};

// The thread-local state, reached through fs:[0x2c] plus tls_index.
struct InlTls {
    char pad0[0xdcc4];
    void *field_dcc4;
    void *field_dccc;
    char pad_dcd0[0xead8 - 0xdcd0];
    int count_ead8;
    char pad_eadc[0xeae0 - 0xeadc];
    int field_eae0;
    char padeae4[0xeb50 - 0xeae4];
    unsigned short field_eb50;
    unsigned short field_eb54;
    char pad_eb56[0x1073c - 0xeb56];
    int field_1073c;
};
extern __declspec(thread) InlTls tls_dcc4;
extern int tls_index;
extern const unsigned char TupCCInverse[];

extern void __fastcall FbvSetBit(tagBV *bv, unsigned bit);
extern unsigned __fastcall FbvNextEx(tagBV *bv, FBVNEXTPOS *pos);
extern tagBLOCK *__fastcall FgFindBlock2(int bit, tagBLOCK *b);
extern tagBLOCK *__fastcall FgFindBlock(int bit);
extern int __fastcall QueryCallSideEffect(Tuple *t);
extern tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
extern char *__fastcall getmem(unsigned size, unsigned align);
extern int __fastcall InlParamBasedSrc(Tuple *a, Tuple *b, tagSYM **sym, int *out);
extern void *__fastcall InlNewParamCmpTable(tagPARAMCMPLIST *list, unsigned short n);

// The whole body is written as one explicit state machine so that every block of the
// original has a counterpart here; the states are named after what they decide.
// @ 0x10083ba0 open other: 2573-byte profiled function with ~160 blocks; complete state-machine body written but the instruction sequence and register allocation are not reproduced
unsigned __fastcall InlCollectBlockCmpInfo(tagFUNC *f, tagBLOCK *b, Tuple *t0,
        CMPARR **cmp_out, unsigned short *count1, unsigned short *count2, unsigned int *out_flag)
{
    enum {
        FIND_BLOCK, EXAMINE_DST, TLS_TEST, ADVANCE_TUPLE, DST_KIND_TEST,
        CALL_SIDE_EFFECT, PARAM_TREE, PARAM_LEAF, BUILD_RECORD, RECURSE_CHILD,
        RECURSE_SECOND, FINISH_RECORD, NEXT_BLOCK, FINISH, CHECK_PREV,
        SCAN_DEFS, CHAIN_RECORD, COLD_RECORD, SYM_LOOKUP, NEW_TABLE,
        BE_SYM, COLD_FIND
    } state = FIND_BLOCK;

    int result = 0;
    InlBlock *root = (InlBlock *)b;
    InlBlock *cur = root;
    InlBlock *next_blk = 0;
    Tuple *tup = 0;
    Tuple *d = 0;
    Tuple *leaf = 0;
    tagPARAMCMP *pc = 0;
    tagPARAMCMP *prev = 0;
    tagSYM *sym = 0;
    tagSYM *besym = 0;
    int mask = 0;
    int pn = 0;
    int found = 0;
    int extra = 0;
    int delta = 0;
    unsigned bit = 0;
    FBVNEXTPOS pos = { 0, 0, { 0 } };
    int s18 = 0, s24 = 0, s2c = 0, s34 = 0, s38 = 0, s3c = 0, s40 = 0;
    int s44 = 0, s48 = 0, s4c = 0;
    int count = 0;
    int count2Local = 0;
    int tmp = 0;

    FbvSetBit(root->bv_a4, (unsigned)root->number_b8);
    bit = FbvNextEx(root->bv_a4, &pos);

    for (;;) {
        switch (state) {
        case FIND_BLOCK:
            if (bit == (unsigned)-1) { state = FINISH; break; }
            cur = (InlBlock *)FgFindBlock2((int)bit, b);
            if (cur->flags_18 & 1) { state = NEXT_BLOCK; break; }
            cur->flags_18 |= 1;
            tup = cur->marker_1c->next;
            if (tup == cur->last_20) { state = NEXT_BLOCK; break; }
            if (!(tup->flags & 1)) { state = NEXT_BLOCK; break; }
            if (tup->opcode == 0x53d || tup->opcode == 0x550) {
                state = CALL_SIDE_EFFECT;
                break;
            }
            state = EXAMINE_DST;
            break;

        case EXAMINE_DST:
            d = tup->dst;
            if (!d) { state = NEXT_BLOCK; break; }
            mask = 1 << (unsigned char)d->kind;
            if (!(mask & 0x6)) { state = NEXT_BLOCK; break; }
            if (((Tuple *)d->field_24)->kind == 5) { state = COLD_RECORD; break; }
            if (tup->kind == 0xe) { state = PARAM_TREE; break; }
            state = TLS_TEST;
            break;

        case TLS_TEST:
            if ((tup->flags & 1) && tup->kind == 0xf) { state = NEXT_BLOCK; break; }
            ++tls_dcc4.count_ead8;
            ++count;
            if (tup->kind == 0x11 || tup->kind == 0x13) { state = ADVANCE_TUPLE; break; }
            if (tup->kind == 0xe) { state = PARAM_TREE; break; }
            {
                char **p = (char **)tls_dcc4.field_dccc;
                if (*(tagFUNC **)(*p + 8) != f) { state = NEXT_BLOCK; break; }
            }
            if (count >= 0x1c2) { state = FINISH; break; }
            if (tup->opcode == 0x510) { state = PARAM_TREE; break; }
            mask = 1;
            tup = tup->dst;
            state = DST_KIND_TEST;
            break;

        case DST_KIND_TEST:
            if (!tup) { state = NEXT_BLOCK; break; }
            s18 = (unsigned char)tup->kind;
            mask = 1 << s18;
            if (!(mask & 0x180)) {
                if (!(mask & 0x18)) {
                    if (!(mask & 0x6)) { state = NEXT_BLOCK; break; }
                }
            }
            if (((Tuple *)tup->field_24)->kind != 5) { state = NEXT_BLOCK; break; }
            leaf = tup->src;
            s3c = 0;
            if (!leaf) { state = FINISH_RECORD; break; }
            mask = 1 << (unsigned char)leaf->kind;
            if (mask & 0x6) { state = SCAN_DEFS; break; }
            state = FINISH_RECORD;
            break;

        case SCAN_DEFS:
            if (((Tuple *)leaf->field_24)->field_14 == 0) { state = CHAIN_RECORD; break; }
            if (!(1 << (unsigned char)leaf->kind & 0x1e) ||
                (unsigned char)leaf->kind == 4) { state = NEXT_BLOCK; break; }
            s48 = (int)((Tuple *)leaf->field_24);
            if (((Tuple *)leaf->field_24)->kind != 5) { state = NEXT_BLOCK; break; }
            {
                char **p = (char **)tls_dcc4.field_dccc;
                if (*(void **)(*p + 4)) { state = FINISH; break; }
            }
            besym = SSGetBESym((tagSYMBOL *)s48);
            pn = Tuple::GetParameterNumber((Tuple *)f, leaf);
            if (pn != 1) { state = NEXT_BLOCK; break; }
            {
                char **p = (char **)tls_dcc4.field_dccc;
                unsigned short *slot = (unsigned short *)((char *)*p + 0xed);
                *slot = (unsigned short)(*slot + (unsigned short)(s3c + 1));
            }
            state = NEXT_BLOCK;
            break;

        case CHAIN_RECORD:
            if (!leaf) { state = NEXT_BLOCK; break; }
            mask = 1 << (unsigned char)leaf->kind;
            if (!(mask & 0x6)) { state = NEXT_BLOCK; break; }
            if (((Tuple *)leaf->field_24)->kind != 5) { state = NEXT_BLOCK; break; }
            pc = (tagPARAMCMP *)((char *)leaf + 0x24);
            if ((unsigned char)((Tuple *)pc)->kind == 5) {
                sym = (tagSYM *)((Tuple *)leaf->field_24);
                state = SYM_LOOKUP;
                break;
            }
            state = NEW_TABLE;
            break;

        case PARAM_TREE:
            leaf = d ? d->src : 0;
            s18 = 0;
            if (!leaf) { state = FINISH_RECORD; break; }
            mask = 1 << (unsigned char)leaf->kind;
            if (!(mask & 0x6)) { state = FINISH_RECORD; break; }
            if (!InlParamBasedSrc(leaf, tup, &sym, &s24)) { state = PARAM_LEAF; break; }
            leaf = d ? d->src : 0;
            if (!leaf || !leaf->next) { state = FINISH_RECORD; break; }
            if (!(1 << (unsigned char)leaf->next->kind & 0x6)) { state = FINISH_RECORD; break; }
            if (!InlParamBasedSrc(leaf->next, tup, &sym, &s24)) { state = FINISH_RECORD; break; }
            state = RECURSE_CHILD;
            break;

        case PARAM_LEAF:
            if (!d) { state = NEXT_BLOCK; break; }
            mask = 1 << (unsigned char)d->kind;
            if (!(mask & 0x6)) { state = NEXT_BLOCK; break; }
            {
                char **p = (char **)tls_dcc4.field_dcc4;
                void *q = *p;
                unsigned char *fld = (unsigned char *)*(char **)q + 0xef;
                ++*fld;
            }
            state = NEXT_BLOCK;
            break;

        case CALL_SIDE_EFFECT:
            if (QueryCallSideEffect(tup)) {
                *out_flag = 1;
            }
            state = NEXT_BLOCK;
            break;

        case SYM_LOOKUP:
            pn = Tuple::GetParameterNumberFromSym((Tuple *)f, sym);
            if (pn == -1) { state = FINISH_RECORD; break; }
            {
                Tuple *use = Tuple::FindUse(tup, &leaf);
                ++count2Local;
                s24 = (int)use;
            }
            state = BUILD_RECORD;
            break;

        case BUILD_RECORD:
            pc = (tagPARAMCMP *)getmem(0x37, 8);
            pc->field_0 = (int)s18;
            pc->param_1a = (unsigned char)pn;
            {
                // and 0x1f000 / sub 0x1000 / neg / sbb / inc / add al,al / xor, and 2
                unsigned b = (tup->type.bits & 0x1f000) - 0x1000;
                unsigned char bit = (unsigned char)((b == 0) ? 2 : 0);
                pc->flags_19 ^= bit;
            }
            state = FINISH_RECORD;
            break;

        case NEW_TABLE:
            result = (int)(size_t)InlNewParamCmpTable((tagPARAMCMPLIST *)s48, (unsigned short)count2Local);
            state = FINISH_RECORD;
            break;

        case BE_SYM:
            besym = SSGetBESym((tagSYMBOL *)s48);
            if (besym && sym && *(int *)((char *)besym + 0xc) == *(int *)((char *)sym + 0xc)) {
                state = NEXT_BLOCK;
                break;
            }
            state = FINISH_RECORD;
            break;

        case COLD_FIND:
            cur = (InlBlock *)FgFindBlock((int)bit);
            state = FIND_BLOCK;
            break;

        case RECURSE_CHILD:
            result = InlCollectBlockCmpInfo(f, (tagBLOCK *)pc->field_4, tup,
                          (CMPARR **)((char *)pc + 0x33), count1,
                          (unsigned short *)((char *)pc + 0x2d), out_flag);
            count += result;
            state = CHECK_PREV;
            break;

        case RECURSE_SECOND:
            result = InlCollectBlockCmpInfo(f, (tagBLOCK *)pc->field_4, tup,
                          (CMPARR **)((char *)pc + 0x2f), count1,
                          (unsigned short *)((char *)pc + 0x2b), out_flag);
            count += result;
            state = FINISH_RECORD;
            break;

        case CHECK_PREV:
            {
                Tuple *p = Tuple::FindPrevInstr(pc ? (Tuple *)pc->field_0 : 0);
                if (p && Tuple::HasFallThrough(p)) {
                    pc->field_27 = 2;
                }
            }
            state = FINISH_RECORD;
            break;

        case COLD_RECORD:
            pc = (tagPARAMCMP *)getmem(0x37, 8);
            pc->field_1f = 0;
            pc->field_23 = 0;
            state = FINISH_RECORD;
            break;

        case ADVANCE_TUPLE:
        case FINISH_RECORD:
        case NEXT_BLOCK:
            tup = cur->marker_1c->next;
            if (tup && tup != cur->last_20) { state = EXAMINE_DST; break; }
            bit = FbvNextEx(root->bv_a4, &pos);
            if (bit == (unsigned)-1) { state = COLD_FIND; break; }
            cur = (InlBlock *)FgFindBlock2((int)bit, b);
            state = FIND_BLOCK;
            break;

        case FINISH:
            *cmp_out = 0;
            *out_flag = 0;
            *count1 = (unsigned short)count;
            *count2 = 0;
            return result;
        }
    }
}
