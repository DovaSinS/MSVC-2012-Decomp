// Warning emission in misc.obj.
#include "fleet/tuple_s057.h"

#pragma pack(push, 1)
struct FuncSym {
    char pad_0[0x3b];                               // 0..0x3a
    unsigned int flags;                             // 0x3b
};
#pragma pack(pop)

struct tagFUNC { FuncSym *sym; };

extern "C" {
    void __cdecl warning(int level, ...);            // ?warning@@YAXIHZZ
    wchar_t *__fastcall und_namew(tagSYMBOL *sym, int); // ?und_namew@@YIPAGPAUtagSYMBOL@@H@Z
    tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *sym); // ?get_nonimport@@YIPAUtagSYMBOL@@PAU1@@Z
}

// @ 0x101d5f70 open frame: the original reserves a stack slot with push/pop ecx and keeps the symbol pointer in eax; the build reuses ecx
void __fastcall MscEmitWarning(tagFUNC *f, Tuple *, unsigned long level)
{
    tagFUNC *self = f;
    FuncSym *s = self->sym;
    if (s->flags & 0x400)
        warning(1, level, und_namew(get_nonimport((tagSYMBOL *)s), 0));
}
