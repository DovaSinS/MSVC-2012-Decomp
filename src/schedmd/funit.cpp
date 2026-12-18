// Reset the functional-unit bookkeeping before scheduling a new region.
struct FuncUnitState {
    int issueCount;
    int field_4;
    int field_8;
};

extern "C" unsigned long __readfsdword(unsigned long offset);

// @ 0x100e5f30 open regalloc: the original loads fs:[2c] into eax and __tls_index into ecx; every source form here emits the two loads in the opposite registers. The loop body and the final clear otherwise match byte for byte.
void __fastcall SchmdResetFuncUnit()
{
    char *tls = *(char **)(__readfsdword(0x2c) + *(int *)0x10304a04 * 4);
    FuncUnitState *units = (FuncUnitState *)(tls + 0x11c08);
    short *count = (short *)(tls + 0x11c40);
    for (int i = 0; i < *count; ++i)
        units[i].issueCount = 0;
    *(int *)(tls + 0x11c4c) = 0;
}
