// build: /EHs-c- /GS
#include "p2dpc.h"

extern const char g_100163b1[];

// @ 0x1022a080 open frame: original reserves 4 more stack bytes and uses push ecx twice; otherwise matches
DPCCodeEmitter::TextBuffer::TextBuffer()
{
    int framePad[1];
    (void)framePad;
    PoolString init(g_100163b1);
    streamObj.rdbuf()->str(init);
    typedef void (PoolString::*TidyFn)(bool, unsigned int);
    TidyFn fn = &PoolString::_Tidy;
    (init.*fn)(0, 1);
    field_b0 = 1;
    field_b4 = 0;
    field_b8 = 1;
    field_bc = 0;
}
