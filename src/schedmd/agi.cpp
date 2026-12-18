// Address-generation interlocks: which instruction's result an address register waits for.
#include "tuple.h"      // Tuple
#include "sym.h"        // tagSYM
#include "symtab.h"     // tls_850; tagGLOBALSTATE

// The dependence-graph structures, with the field offsets used by 17.00.61030 (dag.cpp has the same shapes).
struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8: the producer
    tagDAGNODE *field_c;            // 0xc: the consumer
};

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
};

extern __declspec(thread) unsigned char *tls_113f4;   // base of the register-symbol table
int __fastcall SchAtomAgiStall(tagDAGEDGE *edge, tagSYM *sym);
Tuple *__fastcall SchmdFindIndir(Tuple *t, tagSYM *sym);

// The opcodes at which the flags register is the stalling operand.
static __forceinline bool IsFlagsOpcode(int opcode)
{
    return opcode == 0x1fd || opcode == 0x1d4 || opcode == 0x81 || opcode == 0x80;
}

// The AGI stall of an edge on the symbol `sym`: 1 when the consumer addresses memory through it, else for the one
// register symbol with the flags opcodes. The generic stall model has the atom-level answer.
// @ 0x100e46d0 open other: with two plain search loops it comes to 232 bytes; jumping from both searches into one shared match block (a jump statement the rules bar) gave the same instructions as the original (layout only): the original loads the producer atom before the thread-local read, ends the opcode chain with a shared jne into the match block, and moves the flags-register check after the match code
int __fastcall SchmdAgiStall(tagDAGEDGE *edge, tagSYM *sym)
{
    if (tls_850->flags_398 & 0x40)
        return SchAtomAgiStall(edge, sym);
    Tuple *consumer = edge->field_c->atom;
    Tuple *op;
    for (op = consumer->src; op && op->kind != 6 && op->kind != 5; op = op->next)
        ;
    if (!op)
        for (op = consumer->dst; op && op->kind != 6; op = op->next)
            ;
    if (!op) {
        Tuple *producer = edge->node->atom;
        if ((unsigned char *)sym == tls_113f4 + 0x1f4) {
            if (IsFlagsOpcode(producer->opcode))
                return 0;
            return IsFlagsOpcode(consumer->opcode);
        }
        return 0;
    }
    if (op->dst && (tagSYM *)op->dst->field_28 == sym)
        return 1;
    return op->src && op->src->kind == KIND_REG && (tagSYM *)op->src->field_28 == sym;
}

// The instruction `a` writes a register that the memory operand of `b` addresses through: the instruction
// SchmdFindIndir finds as the memory access `b` is paired with, when `b` reads nothing else that interferes. The
// register symbol goes to *out.
// @ 0x100e7070 open regalloc: same logic; the original keeps the list cursor in esi, b in ebx and out in edi, re-reads the thread block per use and hoists the flags register before the second loop; ours picks ecx/esi/ebx differently
Tuple *__fastcall SchmdFindAGI(Tuple *a, Tuple *b, tagSYM **out)
{
    *out = 0;
    for (Tuple *d = a->dst; d; d = d->next) {
        if (d->kind == 6)
            return 0;
        if (d->kind != KIND_REG)
            continue;
        tagSYM *reg = (tagSYM *)d->field_28;
        if (reg->field_c == (tagSYM *)(tls_113f4 + 0x89e4))
            continue;
        *out = reg;
        if (!reg)
            return 0;
        Tuple *access = SchmdFindIndir(b, reg);
        if (!access)
            return 0;
        Tuple *first = b->src;
        for (Tuple *s = first; s; s = s->next) {
            if (s->kind == KIND_REG && ((tagSYM *)s->field_28)->field_c == (tagSYM *)(tls_113f4 + 0x89e4))
                return 0;
        }
        if (first->kind == KIND_REG && ((tagSYM *)first->field_28)->field_c == *out)
            return 0;
        Tuple *second = first->next;
        if (second->kind == KIND_REG && ((tagSYM *)second->field_28)->field_c == *out) {
            if (second != access->src && second != access->dst)
                return 0;
        }
        return access;
    }
    return 0;
}
