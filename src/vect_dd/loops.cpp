// build: /Ob1
// Loop nesting and subscript records used by data-dependence analysis.
#include "vect.h"

struct tagBV {
    void *nodes;
    unsigned char pool;
};
enum tagMEMPOOL { InnerLoopPool = 9, DependencePool = 0x21 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
char *getmem(unsigned pool, unsigned size);

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};

struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    char field_c[0x10];
};
extern __declspec(thread) unsigned tls_f5c0; // reference count

struct StatementLink {
    tagBLOCK *block;
    StatementLink *next;
    int field_8;
};

struct tagDD_SCC {
    char field_0[0xc];
    StatementLink *statements;
};

class DataDependence {
    static int DD_DeriveRequiredVectorSize(int count, char levels[]);
    static bool DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *loops[]);
    static Tuple *DD_DeriveDoLoopStrideFromIv(Tuple *iv);
    static void DD_SetDoLoopLevels(Tuple *loop, int level);
    static void DD_SetDoLoopLevelsInner(Tuple *loop, int level);
    static void DD_MarkNestWithBadDD(Tuple *loop);
    static void DD_RecordInnerLoopUse(tagBV **uses, int index);
    static tagDDReference *DD_AllocateReference();
    static void DD_PushStmtIntoContainingSCC(tagBLOCK *block, tagDD_SCC *component);
    static Subscript *DD_CreateNPushSubscript(Tuple *owner);
    static Coefficient *DD_CreateNPushCoeff(Subscript *sub, Tuple *iv);
    static bool DD_IsZIV(Subscript *a, Subscript *b);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *iv);
};

static __forceinline VectInfo *LoopInfo(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

static __forceinline VectInfo *LoopForIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return LoopInfo(loop);
}

// @ 0x100ed130 exact
int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    return LoopForIv(iv)->level;
}

// @ 0x100ed850 exact
Tuple *DataDependence::DD_DeriveDoLoopStrideFromIv(Tuple *iv)
{
    return LoopForIv(iv)->stride;
}

// @ 0x100e90a0 exact
int DataDependence::DD_DeriveRequiredVectorSize(int count, char levels[])
{
    int size = 0;
    for (int i = 0; i < count; ++i)
        if (levels[i] > size)
            size = levels[i];
    return size;
}

// @ 0x100ece60 exact
bool DataDependence::DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *[])
{
    for (int i = 0; i < count; ++i)
        if (levels[i] > common)
            return false;
    return true;
}

// @ 0x101a6930 open schedule: the build saves ebx and repeats the sibling test at the bottom instead of jumping to the loop head
void DataDependence::DD_SetDoLoopLevels(Tuple *loop, int level)
{
    for (; loop; loop = LoopInfo(loop)->sibling) {
        LoopInfo(loop)->level = level;
        DD_SetDoLoopLevelsInner(LoopInfo(loop)->inner, level + 1);
    }
}

// @ 0x101a6960 forced 0,5,1,3,4,2
void DataDependence::DD_SetDoLoopLevelsInner(Tuple *loop, int level)
{
    if (!loop)
        return;
    LoopInfo(loop)->level = level;
    if (LoopInfo(loop)->inner)
        DD_SetDoLoopLevelsInner(LoopInfo(loop)->inner, level + 1);
    if (LoopInfo(loop)->sibling)
        DD_SetDoLoopLevels(LoopInfo(loop)->sibling, level);
}

// @ 0x10160b20 exact
void DataDependence::DD_MarkNestWithBadDD(Tuple *loop)
{
    for (; loop; loop = LoopInfo(loop)->outer)
        LoopInfo(loop)->badDependence = true;
}

// @ 0x101aa400 open frame: the build tail-calls SbvSetBit; the original reserves a stack word and returns after the call
void DataDependence::DD_RecordInnerLoopUse(tagBV **uses, int index)
{
    if (!*uses) {
        tagBV *bits = BvAllocPbv(InnerLoopPool);
        bits->pool = InnerLoopPool;
        *uses = bits;
    }
    SbvSetBit(*uses, index);
}

// @ 0x10160af0 exact
tagDDReference *DataDependence::DD_AllocateReference()
{
    tagDDReference *ref = (tagDDReference *)getmem(DependencePool, sizeof(tagDDReference));
    ++tls_f5c0;
    return ref;
}

// @ 0x10167e60 exact
bool DD_ReferenceInLoop(Tuple *loop, tagDDReference *ref)
{
    tagBLOCK *block = (tagBLOCK *)ref->statement->field_2c;
    return loop == block->loop;
}

// @ 0x10191350 open schedule: the build restores edi and esi before testing the old head; forced block order still gives a separate return
void DataDependence::DD_PushStmtIntoContainingSCC(tagBLOCK *block, tagDD_SCC *component)
{
    StatementLink *link = (StatementLink *)getmem(DependencePool, sizeof(StatementLink));
    link->block = block;
    link->next = 0;
    StatementLink *head = component->statements;
    component->statements = link;
    if (head)
        link->next = head;
}

// @ 0x10160330 open schedule: the build restores esi before testing the old head instead of on both return paths even with layout 0,2,1
Subscript *DataDependence::DD_CreateNPushSubscript(Tuple *owner)
{
    Subscript *sub = (Subscript *)getmem(DependencePool, sizeof(Subscript));
    sub->field_28 = 0;
    sub->coefficients = 0;
    sub->owner = owner;
    Subscript *head = (Subscript *)owner->field_14;
    owner->field_14 = (int)sub;
    if (head)
        sub->next = head;
    return sub;
}

// @ 0x101a11a0 open schedule: the build restores esi before testing the old head instead of on both return paths even with layout 0,2,1
Coefficient *DataDependence::DD_CreateNPushCoeff(Subscript *sub, Tuple *)
{
    Coefficient *coeff = (Coefficient *)getmem(DependencePool, sizeof(Coefficient));
    coeff->field_14 = 0;
    coeff->iv = 0;
    coeff->field_c = 0;
    coeff->field_8 = 0;
    coeff->field_10 = 0;
    Coefficient *head = sub->coefficients;
    sub->coefficients = coeff;
    if (head)
        coeff->next = head;
    return coeff;
}

// Zero index variables: neither subscript involves an induction variable.
// @ 0x100ecf00 forced 0,3,1,2,4,6,9,7,8,5,10,11
bool DataDependence::DD_IsZIV(Subscript *a, Subscript *b)
{
    for (Coefficient *c = a->coefficients; c; c = c->next)
        if (c->iv)
            return false;
    for (Coefficient *c = b->coefficients; c; c = c->next)
        if (c->iv)
            return false;
    return true;
}
