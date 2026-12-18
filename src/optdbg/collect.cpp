// BinaryAnnotationEmitter::CollectBinaryAnnotation (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

static void ClearBytes(CodeViewInfo::BinaryAnnotation *b)
{
    ((std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > *)((char *)b + 0x20))->clear();
}

// @ 0x101db1f0 open inline: vector::clear is inlined here, but the original calls it out of line
void BinaryAnnotationEmitter::CollectBinaryAnnotation(bool flag)
{
    if (!emit) {
        ClearBytes(this);
    } else {
        if (field_54 != field_58)
            CodeViewInfo::BinaryAnnotation::AddLine(field_48, field_54, field_58);
        Finish(flag);
    }
}

} // namespace OptDbg
