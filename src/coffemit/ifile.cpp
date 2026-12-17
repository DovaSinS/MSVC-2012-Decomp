// Writing an Ifile buffer out (coffemit.obj).
#include "coffemit.h"

struct IfileState { char field_0[0x4d]; unsigned char flags; };
struct tagIFILE { char field_0[0x10]; IfileState* state; char rest[0x60]; };

void __fastcall IfileCopyToBufferOrFile(int a, tagIFILE* f, char* buf, unsigned len);

// @ 0x101b69e0 open other: the original saves and restores ecx around the body; the build keeps it only in ecx
void __fastcall IfileWrite(tagIFILE* f)
{
    if (!f)
        return;
    IfileState* t = f->state;
    if (t && (t->flags & 2))
        return;
    IfileCopyToBufferOrFile(1, f, 0, (unsigned)f);
}
