#include "p2dpc.h"

// @ 0x10226b40 open regalloc: delta in ecx vs eax; otherwise identical structure.
template <class T>
void __thiscall DPCCodeEmitter::TextBuffer::Append(T v)
{
    std::streampos oldPos = streamObj.tellp();
    streamObj << v;
    std::streampos newPos = streamObj.tellp();
    int delta = (int)(std::streamoff)(newPos - oldPos);
    int saved = field_b0;
    field_b8 += delta;
    field_b4 = saved;
    field_bc = field_b8 - 1;
}

template void __thiscall DPCCodeEmitter::TextBuffer::Append<__int64>(__int64 v);
