// CodeViewInfo::BinaryAnnotation: the byte stream of debug annotations (optdbg.obj).
#include "fleet/optdbg_s038.h"

// @ 0x101dac60 exact
CodeViewInfo::BinaryAnnotation::BinaryAnnotation()
{
    field_18 = 0;
    field_14 = 0;
    state = 0;
}

// @ 0x101dbee0 exact
void CodeViewInfo::BinaryAnnotation::Finish(bool emit)
{
    if (state == 1)
        EncodeOneLine(false);
    if (emit)
        state = 3;
}

// @ 0x101dbc60 exact
void CodeViewInfo::BinaryAnnotation::Encode(unsigned long value)
{
    struct Compressed {
        unsigned pad;
        unsigned char b[4];
    } buf;
    unsigned n = CVCompressData(value, buf.b);
    for (unsigned i = 0; i < n; ++i)
        bytes.push_back(buf.b[i]);
}
