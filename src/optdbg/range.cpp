// CDbgInfoGenerator::GenerateOnStackFullRangeRecord (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dc6f0 open frame: the original reserves the frame with sub esp,0xc, this build uses two push ecx instead
void CDbgInfoGenerator::GenerateOnStackFullRangeRecord(long offset)
{
    struct Rec {
        unsigned short kind;
        unsigned short sub;
        long value;
    } rec = {};
    long dummy;
    (void)&dummy;
    rec.kind = 6;
    rec.sub = 0x1144;
    rec.value = offset;
    CPPCollectionClasses::Array<char, 0x100, CPPCollectionClasses::PooledMemoryAllocator<8> > *buf =
        (CPPCollectionClasses::Array<char, 0x100, CPPCollectionClasses::PooledMemoryAllocator<8> > *)
        ((char *)syms + 8);
    buf->Append((const char &)rec, 8);
}

} // namespace OptDbg
