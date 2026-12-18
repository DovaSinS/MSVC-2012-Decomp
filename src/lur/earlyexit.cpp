// LurEarlyExit: does a loop's early-exit tuple belong to a different nest?
#include "tuple.h"

struct tagLOOP;

extern "C" __declspec(noreturn) void __fastcall assert(const char *msg, int line);
extern const char g_10017760[];

struct EarlyExitNest {
    char pad_0[0xac];
    tagLOOP *owner;                                 // 0xac
};

// @ 0x10173b10 open layout: every instruction matches except the profile's extra jmp to the bottom loop test; a while loop rotates the test to the top with a duplicated test, and a do/while drops the jmp
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t)
{
    Tuple *p = t->src;
    p = *(Tuple **)((char *)p + 0x24);
    p = *(Tuple **)((char *)p + 0x37);
    p = *(Tuple **)((char *)p + 0x18);
    unsigned char k;
    do {
        k = p->kind;
        if (k == 0x19)
            break;
        p = p->prev;
    } while (p);
    if (!p || k != 0x19)
        assert(g_10017760, 0x2378);
    return ((EarlyExitNest *)p->field_28)->owner != loop;
}
