// Align a function start for hot-patching: round a value to a power-of-two
// boundary taken from the symbol, with a small adjustment near the boundary.
#pragma pack(push, 1)
struct HotPatchSym {
    char gap[0x43];
    int alignment;                                  // +0x43, unaligned dword
};
#pragma pack(pop)

struct tagSYMBOL;

// @ 0x100f6960 open regalloc: delta in esi and useSym in eax only with a short-circuit &&; room stays in eax, not edi, and the and-6 idiom is missed
long __fastcall MdmAlignFuncStartForHotPatch(long delta, tagSYMBOL *sym, int useSym, int flag)
{
    long base = useSym ? ((HotPatchSym *)sym)->alignment : 1;
    long mask = base - 1;
    long room = (base - delta) & mask;
    long r;
    if (flag == 0 && delta != 0) {
        if (useSym && room < 6)
            r = 5 + base + delta;
        else
            r = delta - 1 + base;
    } else {
        if (delta == 0)
            return 0;
        r = delta - 1 + base;
    }
    return r & ~mask;
}
