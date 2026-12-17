#include "p2dpc.h"

// @ 0x10226ad0 open regalloc: stack alignment and slot offsets differ; logic matches.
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

template void __thiscall DPCCodeEmitter::TextBuffer::Append<char *>(char *v);
