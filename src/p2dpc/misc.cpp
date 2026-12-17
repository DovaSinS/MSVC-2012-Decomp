// Miscellaneous p2dpc entry points and the shader-descriptor helper.
#include "p2dpc.h"

// @ 0x1022cb00 open other: needs the tagFUNC field layout and context error checks
void DPProcessStubBufferInfoAndContextErrorCheck(tagFUNC *) {}

// @ 0x10237300 open other: needs the thread-local symbol flags and their exact offsets
void UseDwordAddressingMode(tagFUNC *) {}

// @ 0x10236d50 open other: needs the ID3D10Blob reflection calls and string globals
void ShaderDescriptor::SetShaderProperties(ID3D10Blob *) {}
// Assorted DPC emitter queries.
#include "tuple.h"

struct tagLOOP {
    char field_0[8];
    tagLOOP *next;
};

struct tagBLOCK {
    char field_0[0xac];
    tagLOOP *loops;
};

class DPCCodeEmitter {
protected:
    static int __fastcall InLoopNest(tagLOOP *loop, tagBLOCK *block);
    static Tuple *__fastcall GetLastInstrTup(tagBLOCK *block);
    static unsigned int __fastcall GetMathOpPtrToSize(Tuple *t);
    static int __fastcall IsTuplePtr(Tuple *t);
};

extern int __fastcall sub_102349c0(unsigned short op);
extern int __fastcall sub_10234970(unsigned short op);

// @ 0x102343e0 exact
int __fastcall DPCCodeEmitter::InLoopNest(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *l = block->loops; l; l = l->next) {
        if (l == loop)
            return 1;
    }
    return 0;
}

// @ 0x10234180 open regalloc: the original keeps a result in edx across the loop, this build uses eax
Tuple *__fastcall DPCCodeEmitter::GetLastInstrTup(tagBLOCK *block)
{
    Tuple *t = *(Tuple **)((char *)block + 0x20);
    Tuple *end = *(Tuple **)((char *)block + 0x1c);
    while (t != end) {
        if (*(unsigned char *)((char *)t + 0xd) & 1)
            return t;
        t = *(Tuple **)((char *)t + 0x18);
    }
    return 0;
}

// @ 0x102341a0 open regalloc: the original keeps the opcode in edx, this build spills it to esi across both calls
unsigned int __fastcall DPCCodeEmitter::GetMathOpPtrToSize(Tuple *t)
{
    unsigned short op = *(unsigned short *)((char *)t + 0x48);
    if (sub_102349c0(op)) {
        if (!sub_10234970(op))
            return 8;
    }
    return 4;
}

// @ 0x10234b10 open regalloc: the original keeps the mask in edx and the tuple in esi, this build uses the reverse
int __fastcall DPCCodeEmitter::IsTuplePtr(Tuple *t)
{
    unsigned char kind = *(unsigned char *)((char *)t + 0xc);
    if (((2 << kind) & 6) != 0) {
        Tuple *other = (Tuple *)t->field_24;
        if (*(unsigned char *)((char *)other + 0x50) & 1)
            return 1;
        if (kind == 3)
            return 1;
    }
    return 0;
}
