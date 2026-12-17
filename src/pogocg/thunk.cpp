// Thunk creation (pogocg.obj).
#include "pogocg.h"

// @ 0x102080f0 open layout: final link emits lea ecx,[ebx+0x80]/lea edx,[edi+0x80] in the original but ours adds 0x80 to ebx and emits an extra jmp; 286 vs 285 bytes; newseg mangled name also differs
void __fastcall PogoCgCreateThunk(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = (tagCALLGRAPHNODE *)sym->field_58;
    tagCALLGRAPHEDGE *edge = node->field_44;
    if (*(int *)((char *)edge->callees + 8) == -1)
        return;
    unsigned sum = node->field_c3 + g_103fa200->field_c3;
    if (sum < g_103fa200->field_c3 || sum >= 0x3fffffff) {
        *(int *)((char *)edge->callees + 8) = -1;
        return;
    }
    node->field_cb = g_103fa200->field_c3;
    g_103fa200->field_c3 = sum;
    if (PogoNoMDSThunks.value)
        return;
    PogoPrint(0x86, g_1003c76c, und_name_aux(sym, 0, 1));
    tagSYMBOL *dup = PogoCgDuplicateInternalSymbol(sym);
    node->sym = dup;
    *(tagSYMBOL **)((char *)node + 8) = sym;
    sym->flags_ae |= 0x400;
    PogoCgDontProbe(sym);
    sym->flags_ae |= 0x80;
    *(unsigned *)((char *)sym + 0x20) |= 0x400;
    dup->flags_ae |= 0x10;
    dup->field_3b &= 0xfffffdff;
    if (*(unsigned *)((char *)sym + 0x20) & 0x20) {
        unsigned long key = newkey();
        void *seg = newseg((void *)g_10016660, (void *)g_10016728, key, 0, 1);
        seginit(seg);
        *(unsigned *)((char *)seg + 0x43) = Seg_align.value;
        *(void **)((char *)dup + 0xc) = seg;
        *(unsigned char *)((char *)seg + 0x36) |= 0x10;
        *(unsigned *)((char *)dup + 0x20) &= 0xffffffdf;
        tagSYMBOL **dst = (tagSYMBOL **)((char *)dup + 0x80);
        tagSYMBOL **src = (tagSYMBOL **)((char *)sym + 0x80);
        *src = *dst;
        *dst = sym;
        if (*src)
            (*src)->field_84 = src;
        sym->field_84 = dst;
    }
}
