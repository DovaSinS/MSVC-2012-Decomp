#include "fleet/p2dpc_s016.h"

extern char g_1001d550[];
extern char g_10021e80[];

class HLSLEmitter : public DPCCodeEmitter {
    virtual void GenLoopAnnotation(int index);
};

// @ 0x10230cd0 open frame: the original aligns esp to 8 bytes for a local; the source use of that local is not yet known
void HLSLEmitter::GenLoopAnnotation(int index)
{
    unsigned off = (unsigned)index * 0x30;
    void **p = (void **)((char *)loopState + off + 0x18);
    if (*p) {
        text.Append(g_1001d550);
        text.Append(g_10021e80);
    }
}
