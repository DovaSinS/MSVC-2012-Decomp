struct tagSYMBOL {
    char field_0[0x18];
    long offset;
    long size;
    unsigned flags_20;
    char field_24[0x1c];
    unsigned char field_40_0 : 4;
    unsigned char alignLog2 : 4;
};
long allotemp(long size, long align);
void RtcReallocateLocal(tagSYMBOL *sym);

// Puts a local whose address is taken between two guard words.
// @ 0x10047df0 exact
void RtcAllocateAddrTaken(tagSYMBOL *sym)
{
    allotemp(4, 0);
    sym->flags_20 |= 0x800;
    sym->offset = allotemp(sym->size, 1 << sym->alignLog2);
    allotemp(4, 0);
    RtcReallocateLocal(sym);
}
