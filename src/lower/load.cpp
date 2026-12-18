// Load an operand into a fresh register operand, building the RegTuple and OpTuple by hand.
#include "globopt.h"

extern int tls_index;
extern __declspec(thread) void *tls_7ac;
extern __declspec(thread) void *tls_7fc;
extern __declspec(thread) unsigned short tls_dcbc;

tagSYM *__fastcall SymMakeTmpVar(Tuple *t, TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
void __fastcall GCSetPtrRefTuple(Tuple *t);
void __fastcall LoMdReplaceOperand(Tuple *t, Tuple *a, void (*fn)(Tuple *, Tuple *));
void __fastcall LoMdLoadOprToRegHot(Tuple *t, Tuple *operand);
int __fastcall HasVolatileSrc(Tuple *t);
int __fastcall HasVolatileDst(Tuple *t);
void __fastcall Volatilize(Tuple *t, Tuple *a);

extern char RegTuple_vftable[];
extern char OpTuple_vftable[];

// Take a tuple off the front of one of the compiler's free lists, zero it, and mark it live.
static void *__fastcall takeFromPool(void **pool, int size)
{
    void *p = *pool;
    if (!p)
        return 0;
    *pool = *(void **)((char *)p + 4);
    unsigned char *bytes = (unsigned char *)p;
    for (unsigned i = 0; i < (unsigned)size; ++i)
        bytes[i] = 0;
    *(char **)p = 0;
    *((unsigned char *)p + 0xe) |= 1;
    return p;
}

static void __fastcall setLineFromState(Tuple *t)
{
    unsigned short line = tls_dcbc;
    *(unsigned short *)((char *)t + 0x20) = line;
}

// @ 0x100c0550 open layout: profiled; the rebuild of the register/op tuples and the rare copy path were moved cold.
Tuple *__fastcall LoMdLoadOprToReg(Tuple *t, Tuple *operand)
{
    Tuple *where = t->prev;
    TupleType ty = operand->type;
    tagSYM *tmp = SymMakeTmpVar(t, ty);
    unsigned long op = MapOpcode(LoMOVorLEA(operand));

    Tuple *reg = (Tuple *)takeFromPool(&tls_7ac, 0x3c);
    if (!reg)
        reg = (Tuple *)0;
    reg->kind = KIND_REG;
    reg->opcode = op;
    reg->type = ty;
    *(tagSYM **)((char *)reg + 0x24) = tmp;

    Tuple *mov = (Tuple *)takeFromPool(&tls_7fc, 0x3c);
    if (!mov)
        mov = (Tuple *)0;
    mov->kind = 0xc;
    mov->flags |= 1;
    mov->opcode = op;
    mov->type = ty;
    *(void **)mov = OpTuple_vftable;

    Tuple *dst = operand;
    unsigned int dstKindBit = 1u << dst->kind;
    if (dstKindBit & 0xffe) {
        if (*(unsigned int *)((char *)dst + 0x1c) & 0x40) {
            Tuple *copy = Tuple::Copy(dst, 0);
            dst = copy;
        }
        *(unsigned int *)((char *)dst + 0x1c) |= 0x40;
        mov->dst = dst;
    }

    unsigned int operandKindBit = 1u << operand->kind;
    if (operandKindBit & 0xffe) {
        if (!(*(unsigned int *)((char *)operand + 0x1c) & 0x100)) {
            Tuple *copy = Tuple::Copy(operand, 0);
            *(unsigned int *)((char *)copy + 0x1c) |= 0x40;
            mov->src = copy;
        }
    }

    AppendSrcInstrMemRefRegs(mov);
    Tuple::InsertBefore(where, mov);
    setLineFromState(mov);
    GCSetPtrRefTuple(mov);

    if (operandKindBit & 0x7e) {
        if (!HasVolatileSrc(operand)) {
            if (HasVolatileDst(operand))
                Volatilize(operand, reg);
        }
    }

    LoMdReplaceOperand(mov, mov->src, 0);
    Tuple *old = Tuple::ReplaceAndUnlinkSrc(where, reg, operand);
    Tuple::Free(old);
    return reg;
}
