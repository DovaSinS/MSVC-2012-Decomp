// Inserting moves that bring a memory operand into (or out of) a physical register.
#include "tuple.h"
#include "sym.h"

unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);
unsigned HasVolatile(Tuple *t);
void Volatilize(Tuple *t, void *extra);

// @ 0x1004d640 open frame: the original reserves a dead 4-byte stack slot (push ecx / pop ecx) and keeps the volatile branch in a cold piece; this build has neither, 124 bytes instead of 119
void __fastcall NColMdInsertMemOprLoad(Tuple *instr, Tuple *mem, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = mem->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  mem,
                                  Tuple::InsertBefore, instr);
    if (!HasVolatile(mem))
        mov->opcode = MapOpcode(LoMOVorLEA(mem));
    else
        Volatilize(mov, 0);
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
}

// @ 0x101ab7e0 open frame: the original reserves a dead 4-byte stack slot (push ecx / pop ecx) and keeps the volatile branch in a cold piece; this build has neither, 124 bytes instead of 119
void __fastcall NColMdInsertMemOprStore(Tuple *instr, Tuple *mem, tagSYM *sym, tagSYM *physreg)
{
    TupleType ty = mem->type;
    Tuple *mov = Tuple::MakeUnary(0x510, ty,
                                  mem,
                                  Tuple::MakeReg(0x4fb, ty, sym, physreg),
                                  Tuple::InsertAfter, instr);
    if (!HasVolatile(mem))
        mov->opcode = MapOpcode(LoMOVorLEA(mem));
    else
        Volatilize(mov, 0);
    mov->set_region((tagREGION *)instr->block);
    mov->line = instr->line;
}
