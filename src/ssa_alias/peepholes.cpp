// SSA peepholes: late pattern rewrites.
#include "fleet/tuple_s011.h"

// @ 0x10112630 forced 0,1,2,4,5,3
void SsaMarkIndirPhi(Tuple *phi, Tuple *operand)
{
    if (operand->kind == 6 || (operand->kind == 7 && (operand->prev->flags & 8)))
        phi->flags |= 8;
    else
        phi->flags &= ~8;
}

// @ 0x101e5610 exact
Tuple *SsaDeriveInstrDef(Tuple *t)
{
    if (t->field_14 & 3)
        return t;
    return (Tuple *)t->field_14;
}

// @ 0x101e60e0 exact
Tuple *SsaRipThroughLoad(Tuple *t)
{
    Tuple *src = t->src;
    if (src->field_14 & ~3u)
        return src;
    return src->prev;
}

// @ 0x101e5620 exact
int SsaGoptDeriveRvalDefNo(Tuple *t)
{
    int v = t->field_14;
    if (v & 3)
        return (unsigned)v >> 2;
    Tuple *p = (Tuple *)v;
    if ((unsigned char)p->field_14 & 3)
        return (unsigned)p->field_14 >> 2;
    return (unsigned)((Tuple *)p->field_14)->field_14 >> 2;
}

struct tagKillAct {
    struct SsaKillObject *object;                      // field_0
    tagKillAct *next;                                  // field_4
};

struct SsaKillObject {
    int state;                                         // field_0; 3 means killed
    int field_4[4];
    tagKillAct *child;                                 // field_14
};

// @ 0x101e5fc0 exact
void SsaOptKillWith(tagKillAct *act)
{
    for (; act; act = act->next) {
        SsaKillObject *obj = act->object;
        if (!obj || obj->state == 3)
            break;
        tagKillAct *child = obj->child;
        obj->state = 3;
        if (child)
            SsaOptKillWith(child);
    }
}

struct tagSYM;
struct tagBLOCK;

int SsaOptHshRegOrUnaliasedSym(tagSYM *sym);

extern __declspec(thread) SsaKillObject **tls_11464;   // kill objects by symbol hash

// @ 0x101e5f90 open frame: the original reserves a dead 4-byte slot with push ecx/pop ecx, the build needs no slot
void SsaOptKillRegSetElement(tagSYM *sym, Tuple *t1, Tuple *t2, tagBLOCK *block)
{
    SsaKillObject *obj = tls_11464[SsaOptHshRegOrUnaliasedSym(sym)];
    if (obj)
        obj->state = 3;
}

struct tagOPTRENAME {
    int state;                                         // field_0; 3 means killed
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
};

Tuple *SsaObtainTosAndOperandsForPhi(Tuple *t, tagOPTRENAME **out);

int SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);

extern __declspec(thread) void **tls_11460;
extern __declspec(thread) char **tls_11468;
extern __declspec(thread) int tls_11498;
extern __declspec(thread) void **tls_11490;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114b8;

// @ 0x101e60a0 exact
void SsaOptRenamePhiArg(Tuple *t, int n)
{
    tagOPTRENAME *def;
    Tuple *list = SsaObtainTosAndOperandsForPhi(t, &def);
    if (!def)
        return;
    if (def->state == 3)
        return;
    Tuple *p = list;
    while (n != 0) {
        p = p->next;
        --n;
    }
    p->prev = def->field_8;
    ++def->field_10;
}

// @ 0x101e5a30 open schedule: the original hoists the field_28 load before the flag test into edx, the build loads it after
Tuple *SsaObtainTosAndOperandsForPhi(Tuple *t, tagOPTRENAME **out)
{
    Tuple *src = t->src;
    tagOPTRENAME *result;
    if (src->kind == 7) {
        void **table = t->flags & 8 ? (void **)tls_11460 : (void **)tls_11468;
        result = (tagOPTRENAME *)table[src->field_28];
    } else {
        result = SsaOptTos(SsaOptHshLeaf(src), src);
    }
    *out = result;
    return src;
}

enum SSA_CONTEXT {
    SSA_CONTEXT_ONE = 1,
};

int SsaOptIgnoreOperation(Tuple *t);
int SsaOptHshInstr(Tuple *t);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *renamed, int flag);

// @ 0x101e6040 open frame: the original saves edi in the prologue, the build saves it just before its first use
void SsaOptRenameOperation(Tuple *t, tagBLOCK *block)
{
    if (SsaOptIgnoreOperation(t))
        return;
    int hash = SsaOptHshInstr(t);
    tagOPTRENAME *def = SsaOptTos(hash, t);
    if (def && def->state != 3) {
        t->field_14 = (int)def->field_8;
        ++def->field_10;
        return;
    }
    tagOPTRENAME *renamed = SsaOptPushDefRename(t, SSA_CONTEXT_ONE, t, hash, block);
    SsaThreadKillActions(t, renamed, 1);
}

extern __declspec(thread) tagSYM **tls_11488;
int SsaGoptDeriveRvalDefNo(Tuple *t);

// @ 0x101e57b0 open frame: the original saves ebx in the prologue, the build saves it just before its first use
void SsaGoptRenameOperation(Tuple *t, tagBLOCK *block)
{
    if (SsaOptIgnoreOperation(t))
        return;
    if (!(t->field_14 & ~3u))
        return;
    int defno = SsaGoptDeriveRvalDefNo(t);
    tagSYM *sym = tls_11488[defno];
    int hash = (int)sym;
    tagOPTRENAME *def = SsaOptTos(hash, t);
    if (def && def->state != 3) {
        t->field_14 = (int)def->field_8;
        ++def->field_10;
        return;
    }
    tagOPTRENAME *renamed = SsaOptPushDefRename(t, SSA_CONTEXT_ONE, t, hash, block);
    SsaThreadKillActions(t, renamed, 2);
}

extern "C" void *__fastcall getmem(int fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

// @ 0x101e5830 open other: the original keeps the two allocation branches separate, the build tail-merges them
void SsaIncreaseCurrentVarLimit()
{
    void **table1 = tls_11460;
    char **table2 = tls_11468;
    unsigned oldCount = (unsigned)tls_11498;
    unsigned count = oldCount * 2;
    unsigned bytes = count * 4;
    if (table1) {
        void **p = (void **)getmem(0x18, bytes);
        tls_11460 = p;
        memcpy(p, table1, (unsigned)tls_11498 * 4);
    }
    if (table2) {
        char **p = (char **)getmem(0x18, bytes);
        tls_11468 = p;
        memcpy(p, table2, oldCount * 4);
    }
    tls_11498 = (int)count;
}

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                                // field_8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;
};

struct ScalarList {
    int field_0;
    int field_4;
    int field_8;
    ScalarList *field_c;
    ScalarList *field_10;
};

int ItfPartialInterf(Tuple *a, Tuple *b);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *t);

// @ 0x101e58c0 open layout: the original keeps the early-exit epilogue within the function, the build moves it to a cold block afterward
void SsaKillCurrentUnaliasedScalars(Tuple *t)
{
    int hash = SsaOptHshLeaf(t);
    SsaKillObject *obj = tls_11464[hash];
    ScalarList *p = 0;
    if (obj && obj->child) {
        SsaOptKillWith(obj->child);
        p = (ScalarList *)SsaOptUnaliasedScalarSym(t)->field_c;
    }
    while (p) {
        int h2 = SsaOptHshLeaf(t);
        SsaKillObject *obj2 = tls_11464[h2];
        if (obj2 && ItfPartialInterf((Tuple *)obj->field_4[1], (Tuple *)obj2->field_4[1]))
            SsaOptKillWith(obj2->child);
        p = p->field_10;
    }
}

struct HshEntry {
    HshEntry *field_0;
    int field_4;
    void *field_8;
};

// @ 0x101e5ce0 open schedule: the original loads sym->field_c into a stack local before dividing, the build divides a register copy; register assignment of the hash bucket also differs
int SsaOptHshRegOrUnaliasedSym(tagSYM *sym)
{
    void *p = sym->field_c;
    unsigned bucket = ((tagSYM *)p)->field_20 % 0xd3;
    HshEntry *e = (HshEntry *)tls_11490[bucket];
    while (e) {
        void *cand = e->field_8;
        void *key = tls_114b8 ? p : (void *)sym;
        int match = ((tagSYM *)key)->field_20 == ((tagSYM *)cand)->field_20 &&
                    ((tagSYM *)key)->kind == ((tagSYM *)cand)->kind;
        if (match)
            return e->field_4;
        e = e->field_0;
    }
    HshEntry *n = (HshEntry *)getmem(0x17, 0xc);
    ++tls_114a0;
    n->field_4 = tls_114a0;
    if (tls_114b8)
        n->field_8 = p;
    n->field_0 = (HshEntry *)tls_11490[bucket];
    tls_11490[bucket] = n;
    return tls_114a0;
}

struct tagSBVNEXTPOS { int field_0, field_4, field_8; };
struct tagBV { int field_0[9]; };
unsigned SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
extern __declspec(thread) char *tls_113f4;

// @ 0x101e5ff0 open regalloc: the original passes stale registers as the last three call arguments, the build reloads them
void SsaOptKillWithRegSet(Tuple *t1, Tuple *t2, tagBLOCK *block)
{
    tagBV *bv = (tagBV *)t1->field_24;
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != -1) {
        tagSYM *sym = (tagSYM *)(tls_113f4 + idx * 100);
        SsaOptKillRegSetElement(sym, t1, t2, block);
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e5db0 open schedule: the original loads kind after the first opcode compare, the build loads it first; the final test also uses a branch where the build uses sete
int SsaOptIgnoreOperation(Tuple *t)
{
    unsigned op = (unsigned)t->opcode;
    unsigned char kind = t->kind;
    if (op == 0x50d || (kind == 0x15 && op == 0x555) ||
        op == 0x510 || op == 0x553 || op == 0x54e || op == 0x528 ||
        op == 0x51e || op == 0x512 || op == 0x546 || op == 0x547 ||
        op == 0x545)
        return 1;
    if (kind == 0x14)
        return 1;
    return 0;
}

// @ 0x101e5a80 open other: hash-table insertion with SsaDetermineIndirBucket/SsaCmpTupleTrees not yet reconstructed
int SsaOptHshEa(Tuple *t) { return 0; }

// @ 0x101e5b10 open other: large instruction hash function with many opcode cases not yet reconstructed
int SsaOptHshInstr(Tuple *t) { return 0; }

// 0x101e5640 SsaGoptPopTup: not yet reconstructed (MSVC name-compression mismatch prevents declaring the exact symbol)

// @ 0x101e5950 open other: Lopt rename function with RegAttrib table not yet reconstructed
void SsaLoptRenameInstrOperation(Tuple *t, tagBLOCK *block, int arg) {}

// @ 0x101e5e20 open other: unaliased-use inclusion walk not yet reconstructed
void SsaOptIncludeAllUnaliasedUses(tagFUNC *func) {}

// @ 0x101e60f0 open other: thread-kill-actions walk not yet reconstructed
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *ren, int flag) {}
