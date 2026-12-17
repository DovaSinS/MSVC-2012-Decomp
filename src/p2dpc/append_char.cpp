#include "p2dpc.h"

// @ 0x10226a00 open regalloc: frame 0x30 vs 0x34; otherwise identical structure.
template <class T>
void __thiscall DPCCodeEmitter::TextBuffer::Append(T v)
{
    std::streampos oldPos = streamObj.tellp();
    streamObj << v;
    std::streampos newPos = streamObj.tellp();
    int delta = (int)(newPos - oldPos);
    int saved = field_b0;
    field_b8 += delta;
    field_b4 = saved;
    field_bc = field_b8 - 1;
}

template void __thiscall DPCCodeEmitter::TextBuffer::Append<char>(char v);
