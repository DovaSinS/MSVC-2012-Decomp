#include "fleet/p2dpc_s016.h"

extern "C" void *__fastcall sub_102342d0();
extern "C" int __fastcall sub_10234800();

struct LoopNode {
    char pad[0x10];
    unsigned int field_10;
    char pad2[0xc];
    unsigned int field_1c;
    void *field_20;
    LoopNode *next;
};

// @ 0x1022c960 open regalloc: the original keeps the loop state in esi/edi; the build assigns other registers
int __fastcall sub_1022c960(LoopNode *loop)
{
    if (!*(unsigned int *)((char *)sub_102342d0() + 0x1c))
        return 0;
    LoopNode *end = *(LoopNode **)((char *)loop + 0x18);
    LoopNode *cur = *(LoopNode **)((char *)loop + 0x14);
    while (cur != end) {
        LoopNode *n = *(LoopNode **)((char *)cur + 0x1c);
        void *p = *(void **)((char *)n + 4);
        while (*(unsigned char *)((char *)p + 0xd) & 1) {
            if (sub_10234800())
                return 1;
            p = *(void **)((char *)p + 4);
        }
        if (p == *(void **)((char *)cur + 0x20))
            cur = *(LoopNode **)cur;
        else
            cur = *(LoopNode **)((char *)cur + 0x1c);
    }
    return 0;
}
