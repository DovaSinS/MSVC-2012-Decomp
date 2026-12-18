// Dead-store removal entry point.
#include "tuple.h"

struct tagBLOCK;
struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagLOOP *field_10;
    tagLOOP *field_14;
};

tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
void GdfRemoveDeadStores(tagBLOCK *block, tagBLOCK *last);

struct DeadStoreState {
    char field_0[0xde62];
    char flag;                      // 0xde62
};
extern __declspec(thread) DeadStoreState tls_0;

// @ 0x10106240 open regalloc: the original hoists the thread-local base into ebx/edi in the prologue and keeps `inner` in esi; this build recomputes the TLS base at each store and places the cold blocks in the other order
void LoptDeadStores(tagLOOP *loop, int flags)
{
    tagLOOP *inner;
    if (flags & 2)
        inner = loop->field_14;
    else if (flags & 1)
        inner = loop->field_10;
    else {
        tls_0.flag = 1;
        return;
    }
    GdfRemoveDeadStores((tagBLOCK *)inner, LoptGetLastBlock(loop));
    tls_0.flag = 0;
}
