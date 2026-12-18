struct tagVALTABLEENTRY {
    int field_0;
    int useCount;
    int field_8;
};

// 1 when nothing uses the value table entry any more.
// @ 0x101a8040 exact
int VtIsUseCountZero(tagVALTABLEENTRY *table, unsigned index)
{
    return table[index].useCount == 0;
}
