#include "fleet/p2dpc_s016.h"

extern "C" void *__fastcall sub_102342d0();
extern "C" int IsDPDebugInfoGenerationEnabled();
extern "C" void __fastcall StartTuple(void *self, Tuple *t, unsigned a, unsigned short b, unsigned c, unsigned d);

// @ 0x10236cd0 open regalloc: the original saves `this` with push ecx / pop ecx around a call; the build keeps it in a register throughout
void DPCCodeEmitter::SetCurrentTuple(Tuple *t)
{
    if (t) {
        void *st = sub_102342d0();
        if (t != *(Tuple **)((char *)st + 0x84)) {
            current = t;
            if (IsDPDebugInfoGenerationEnabled()) {
                DPCCodeEmitter *self = this;
                StartTuple(self->fc, t, self->c8, self->d0, self->cc, self->d4);
            }
        }
    }
}
