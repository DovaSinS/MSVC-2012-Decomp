// Lowering entry for a function: WvmLoEntry in lowerw.obj.
#include <stddef.h>

struct tagFUNC;
struct tagCALLSIGNATURE;

class Tuple {
public:
    int field_0;
    int field_4;
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;               // 0x10
    int field_14;
    void *field_18;             // 0x18
    void *field_1c;             // 0x1c
    void *field_20;             // 0x20
    void *field_24;             // 0x24
    void *field_28;             // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static tagCALLSIGNATURE *__fastcall GetCallSignature(Tuple *t);
};

void __fastcall WvmMoveTuple(Tuple *t);
char *__fastcall getmem(unsigned pool, unsigned size);

struct CallSigNode {
    int field_0;
    tagCALLSIGNATURE *field_4;
    void *field_8;
    int field_c;
};

// @ 0x101b0620 open frame: the original saves the unused ECX argument with a dead push ecx/pop ecx pair
void __fastcall WvmLoEntry(tagFUNC *func, Tuple *t)
{
    WvmMoveTuple(t);
    tagCALLSIGNATURE *sig = Tuple::GetCallSignature(t);
    CallSigNode *node = (CallSigNode *)getmem(0, 0x10);
    node->field_0 = 0;
    node->field_4 = sig;
    void **p = (void **)t->field_28;
    t->src = (Tuple *)node;
    node->field_8 = *p;
}
