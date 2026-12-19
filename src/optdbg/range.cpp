// CDbgInfoGenerator::GenerateOnStackFullRangeRecord (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {
// The buffer at syms+8 is an Array<unsigned char, 0x400, PooledMemoryAllocator<0>>
// whose Append takes a pointer (public name ?Append@?$Array@E$0EAA@...$0A@@...QAEXQBEI@Z).
template <>
struct Array<unsigned char, 0x400, PooledMemoryAllocator<0> > {
    void Append(const unsigned char * const, unsigned);
};
}

namespace OptDbg {

// @ 0x101dc6f0 exact
void CDbgInfoGenerator::GenerateOnStackFullRangeRecord(long offset)
{
    struct Rec {
        unsigned short kind;
        unsigned short sub;
        long value;
    };
    struct Frame {
        Frame() : rec() {}
        long dummy;
        Rec rec;
    } frame;
    frame.rec.kind = 6;
    frame.rec.sub = 0x1144;
    frame.rec.value = offset;
    CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > *buf =
        (CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > *)
        ((char *)syms + 8);
    buf->Append((const unsigned char *)&frame.rec, 8);
}

} // namespace OptDbg
