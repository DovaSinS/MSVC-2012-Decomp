// BinaryAnnotationEmitter::CollectBinaryAnnotation (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// vector<unsigned char, UTCPoolAllocator<8, unsigned char>>::clear, called by
// address: the header definition inlines to a single store in this build, but
// the original calls it out of line.
void __fastcall sub_100f2350(void *vec);

// @ 0x101db1f0 exact
void BinaryAnnotationEmitter::CollectBinaryAnnotation(bool flag)
{
    if (!emit) {
        sub_100f2350(&bytes);
    } else {
        if (field_54 != field_58)
            CodeViewInfo::BinaryAnnotation::AddLine(field_48, field_54, field_58);
        Finish(flag);
    }
}

} // namespace OptDbg
