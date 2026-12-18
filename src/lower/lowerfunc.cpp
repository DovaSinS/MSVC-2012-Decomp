// The driver that runs all the lowering passes over one function.
#include "tuple.h"

extern int RTC_GZFlag;
extern int FWvmSafe;
extern TupleType g_103fa6fc;
extern __declspec(thread) unsigned char tls_0[];

void    *__fastcall BvAllocPbv(int nbits);
void     __fastcall SbvFreeList(void *bv);
void     __fastcall freemem(int pool);
void     __fastcall MscAssignWarning(int line, int kind, __int64 info);
Tuple   *__fastcall LoLowerTuple(Tuple *t);
void     __fastcall LoLegalize(Tuple *t);
void     __fastcall CCSetUse(Tuple *t);
void     __fastcall LoTurnFloatIntoInt(tagFUNC *fn);
void     __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
int      __fastcall LoTrulySmallMB(Tuple *t);
void     __fastcall Remove(Tuple *t, int);
void     __fastcall FgBuildFlowGraphMinimal(tagFUNC *fn);
void     __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *fn);
void     __fastcall PogoPreLower(tagFUNC *fn);
tagSYM  *__fastcall SymKeyToSym(unsigned key);
void     __fastcall ReassociateSymbolTagSearchBackward(tagSYM *sym, Tuple *t, int tag);

// The part of the function header the lowering driver reads.
struct LowerFunc {
    char pad0[8];               // 0x00
    void *field_8;              // 0x08
    char pad_c[0x24];           // 0x0c
    void *field_30;             // 0x30
    char pad_34[0x14];          // 0x34
    int field_48;               // 0x48
    char pad_4c[0x98];          // 0x4c
    unsigned flags_e4;          // 0xe4
    unsigned flags_e8;          // 0xe8
};

static inline unsigned char *ts() { return tls_0; }

// One operand slot of an instruction: decide whether it still needs lowering.
static void lower_operand(tagFUNC *fn, Tuple *leaf, Tuple **dstOut)
{
    if (!leaf)
        return;
    Tuple *def = (Tuple *)leaf->sym;
    if (!def || !def->src)
        return;
    if (leaf->type.bits == g_103fa6fc.bits)
        return;
    unsigned base = leaf->type.BaseType();
    if (base == 6 || base == 7) {
        *dstOut = def;
        return;
    }
    Tuple *instr = (Tuple *)def->src;
    if (instr->opcode == 0x50d) {
        lower_operand(fn, (Tuple *)leaf->next, dstOut);
    }
}

// The warning/cold work done for a lowered instruction.
static void finish_instr(tagFUNC *fn, Tuple *instr, Tuple *first)
{
    if (!instr)
        return;
    if (instr->opcode == 0x510 || instr->opcode == 0x525)
        return;
    LoLegalize(instr);
    if (instr->src)
        CCSetUse(instr->src);
    if (instr->kind == 0xe)
        MscAssignWarning(instr->line, instr->field_22, instr->field_2c);
}

// @ 0x10144c70 open other: the pass ordering, the per-operand lowering state machine and its cold block placement all differ; every pass and cold path is invoked
void Lower(tagFUNC *fn)
{
    unsigned char *s = ts();
    *(int *)(s + 0x116b0) = 0;
    *(int *)(s + 0x116ac) = 0;
    *(int *)(s + 0x116b4) = 0;
    *(int *)(s + 0x116a8) = 0;

    void *state = *(void **)(s + 0x850);
    bool skip = false;
    if (*(int *)((char *)state + 0x394) & 0x8000000)
        skip = true;
    if (*(int *)(s + 0xdcdc))
        skip = true;
    if (RTC_GZFlag)
        skip = true;
    if (!skip) {
        *(int *)(s + 0x116b8) = 0;
        void *bv = BvAllocPbv(9);
        *(unsigned char *)((char *)bv + 4) = 9;
        *(void **)(s + 0xed60) = bv;
        bv = BvAllocPbv(9);
        *(unsigned char *)((char *)bv + 4) = 9;
        *(void **)(s + 0xed64) = bv;
    }

    LowerFunc *f = (LowerFunc *)fn;
    if (f->flags_e4 & 0x80000) {
        FgBuildFlowGraphMinimal(fn);
        RgnPropagateRegionsThruFlowGraph(fn);
    } else if (f->field_30) {
        Tuple *head = (Tuple *)f->field_30;
        if (head->flags & 1)
            FgBuildFlowGraphMinimal(fn);
        if (head->next) {
            PogoPreLower(fn);
        }
    }

    if (f->flags_e4 & 0x80000)
        PogoPreLower(fn);
    if (*(int *)(s + 0x1073c))
        PogoPreLower(fn);
    if (*(int *)(s + 0xdcf4))
        return;

    if (FWvmSafe && (f->flags_e4 & 0x80))
        LoTurnFloatIntoInt(fn);

    // Walk the function's instruction chain.
    Tuple *first = *(Tuple **)((char *)f->field_8 + 4);
    first = (Tuple *)first->field_24;
    while (first) {
        unsigned short line = first->line;
        *(unsigned short *)(s + 0xdcbc) = line;
        if (line)
            *(int *)(s + 0xdcb0) = (int)line + f->field_48;

        Tuple *instr = first;
        Tuple *leaf = first->src;
        Tuple *def = 0;
        while (leaf) {
            lower_operand(fn, leaf, &def);
            if (def && LoTrulySmallMB(def)) {
                SymSetSyDef(0, def);
                Remove(def, 0);
                def = 0;
            }
            instr = LoLowerTuple(instr);
            finish_instr(fn, instr, first);
            leaf = leaf->next;
            instr = instr->next;
        }

        if (first->opcode == 0x50d || first->opcode == 0x524) {
            Tuple *dst = first->dst;
            if (dst && dst->kind == 1) {
                Tuple *a28 = (Tuple *)dst->field_28;
                if (a28 && a28->kind != 1)
                    ReassociateSymbolTagSearchBackward((tagSYM *)dst->sym, first, dst->kind);
            }
        }
        if (first->kind == 2) {
            Tuple *nxt = (Tuple *)first->next;
            if (nxt && !(nxt->flags & 1))
                SymSetSyDef(0, 0);
        }
        first = (Tuple *)first->field_24;
    }

    // Reclaim the two bit-vector pools.
    void *bv = *(void **)(s + 0xed60);
    if (bv) {
        SbvFreeList(bv);
        int n = *(signed char *)((char *)bv + 4);
        void **head = (void **)(s + 0x5c0 + n * 4);
        *(void **)bv = *head;
        *head = bv;
    }
    bv = *(void **)(s + 0xed64);
    if (bv) {
        SbvFreeList(bv);
        int n = *(signed char *)((char *)bv + 4);
        void **head = (void **)(s + 0x5c8 + n * 4);
        *(void **)bv = *head;
        *head = bv;
    }
    freemem(9);
}
