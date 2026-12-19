// build: /EHs-c-
#include "record_layout.h"

namespace CPPCollectionClasses {
template<int Bytes, class Alloc>
__forceinline Buffer<Bytes, Alloc>::Buffer()
{
    this->data = storage;
    this->ownsBuffer = 0;
    this->length = 0;
    this->size = Bytes;
}
}

namespace DebugInfoClasses {
// @ 0x100ffcf0 exact
DebugSSubsection::DebugSSubsection(int type) : kind(type)
{
}
}
