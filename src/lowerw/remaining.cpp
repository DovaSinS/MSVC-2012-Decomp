// Remaining lowerw.obj functions. Best-effort source with notes where codegen still differs.
#include "fleet/lowerw_s007.h"
#include <string.h>

extern "C" void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmLoMoveOpcode(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmCheckGeneratingInstruction(Tuple *, int);
extern "C" void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
extern "C" Tuple *__fastcall FindUse(Tuple *, void *);
extern "C" void __fastcall RemoveSrc(Tuple *, Tuple *);
extern "C" void __fastcall RemoveDst(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmGetTypeSigSrc(Tuple *);

extern "C" char *__cdecl __NMSG_TEXT(int);
extern "C" void __fastcall assert(int, void *);
extern "C" void __fastcall newsym(int);
extern "C" int __fastcall newkey();
extern "C" void __fastcall SSSetKey(void *, int);
extern "C" char *__fastcall pstrdup(char *, int);
extern "C" void __fastcall SsrTryAddEntryPredefinedInfo(void *);
extern "C" void *__fastcall FgBuildFlowGraphMinimal(tagFUNC *);
extern "C" void __fastcall FindPrevOpcode(Tuple *, int);
extern "C" Tuple *__fastcall FindPrev(Tuple *, int);
extern "C" void *__fastcall SehGetScopeGotoLabel(void *, int, int);
extern "C" void __fastcall Remove(Tuple *);
extern "C" int __fastcall QuerySideEffectHelper(Tuple *, int);
extern "C" void __fastcall WvmLowerSrcToTmp(Tuple *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);

// These are objects whose addresses (not contents) fill the table.
extern "C" char g_103f9f08, g_103f9f48, g_103f9f88, g_103f9fc8, g_103fa008, g_103fa048, g_103fa088;
extern "C" int g_103fa10c;
extern "C" unsigned char g_100056d5[], g_10005545[];
extern "C" void *g_103f99c4;
extern "C" void *g_103fa120, *g_103fa124, *g_103fa128, *g_103fa118, *g_103fa11c, *g_103fa114, *g_103fa110;
extern "C" void *g_1003ac88, *g_1003adf8, *g_1003ae34, *g_102e7688;
extern "C" int tls_index;

// A state-machine result code.
enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

struct FlowNode {
    void *field_0;
    FlowNode *field_4;
    void *field_8;
    void *field_c;
    unsigned flags_18;
    void *field_1c;
    void *field_20;
};

enum LoCvtOp { LO_CVT_NONE = 0 };

template <class T> struct BaseTypeMap;

// The map whose constructor initialises the global table.
template <> class BaseTypeMap<LoCvtOp> {
public:
    void *slot[7];
};

template <> class BaseTypeMap<const BaseTypeMap<LoCvtOp> *> {
public:
    BaseTypeMap(const BaseTypeMap<LoCvtOp> *, const BaseTypeMap<LoCvtOp> *, const BaseTypeMap<LoCvtOp> *,
                const BaseTypeMap<LoCvtOp> *, const BaseTypeMap<LoCvtOp> *, const BaseTypeMap<LoCvtOp> *,
                const BaseTypeMap<LoCvtOp> *);
};

// @ 0x101f2340 open layout: this is a static table initializer emitted as a constructor
extern "C" void *g_103fa0c8[7];

BaseTypeMap<const BaseTypeMap<LoCvtOp> *>::BaseTypeMap(
    const BaseTypeMap<LoCvtOp> *a1, const BaseTypeMap<LoCvtOp> *a2, const BaseTypeMap<LoCvtOp> *a3,
    const BaseTypeMap<LoCvtOp> *a4, const BaseTypeMap<LoCvtOp> *a5, const BaseTypeMap<LoCvtOp> *a6,
    const BaseTypeMap<LoCvtOp> *a7)
{
    g_103fa0c8[0] = (void *)&g_103f9f08;
    g_103fa0c8[1] = (void *)&g_103f9f48;
    g_103fa0c8[2] = (void *)&g_103f9f88;
    g_103fa0c8[3] = (void *)&g_103f9fc8;
    g_103fa0c8[4] = (void *)&g_103fa008;
    g_103fa0c8[5] = (void *)&g_103fa048;
    g_103fa0c8[6] = (void *)&g_103fa088;
}

// @ 0x101f3b50 open layout: the original uses a jump table and a cold area; plain source uses branches
void __fastcall WvmLowerSrcsToTmps(Tuple *t)
{
    unsigned op = t->opcode - 0x5af;
    if (op > 0x37)
        return;
    if (op == 2) {
        WvmLowerSrcToTmp(t, (Tuple *)t->prev);
        return;
    }
    if (op == 3) {
        Tuple *s = (Tuple *)t->prev;
        WvmLowerSrcToTmp(t, s);
        WvmLowerSrcToTmp(t, s->prev);
    }
}

// @ 0x101f2c50 open regalloc: the original uses a table lookup for opcode classes and several EBP locals
void __fastcall WvmDeleteExpression(Tuple *t, unsigned long flags)
{
    int count = *(signed char *)&g_100056d5[flags];
    if (!t || !count || t->kind == 0xe)
        return;
    if (QuerySideEffectHelper(t, 1) || t->kind == 0x1a || t->opcode == 0x5a1)
        return;
    int op = t->opcode;
    Remove(t);
    count += *(signed char *)&g_100056d5[op] - *(signed char *)&g_10005545[op];
    while (count-- > 0)
        WvmMakeInstr(0x671, 0, *(void **)g_103f99c4);
}

// A symbol with a flags word, as used by the intrinsic conversion.
struct IntrinSym {
    char field_0[0x20];
    unsigned flags_20;
};

// @ 0x101f2760 open regalloc: the original reads TLS directly and uses tail calls; plain source uses a frame
Tuple *__fastcall WvmChangeIntrinToCall(Tuple *t, unsigned char flag)
{
    void *tls = *(void **)(*(char **)tls_index + 8);
    IntrinSym *sym = *(IntrinSym **)((char *)t + 0x3c);
    sym->flags_20 |= 0x800;
    (void)tls; (void)flag;
    return t;
}
