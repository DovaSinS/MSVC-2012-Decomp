// Transfer two liveness bits across a range of blocks.
struct tagBV;
unsigned char SbvTransferSetBit(tagBV *, unsigned long, unsigned long);

struct BlockData {
    tagBV *field_0;                                 // 0x0
    tagBV *field_4;                                 // 0x4
    char pad[0x34 - 0x8];
};

extern __declspec(thread) BlockData *tls_f648;

// @ 0x101870e0 open regalloc: the original keeps the table in esi, a byte offset in ebx and the count in edi; the build folds base+offset into edi and keeps the count in esi
void NColReplaceLivenessBits(unsigned start, unsigned end, unsigned from, unsigned to)
{
    if (start > end)
        return;
    unsigned count = end - start + 1;
    BlockData *table = tls_f648;
    unsigned offset = start * 0x34;
    do {
        SbvTransferSetBit(*(tagBV **)((char *)table + offset), from, to);
        SbvTransferSetBit(*(tagBV **)((char *)table + offset + 4), from, to);
        offset += 0x34;
    } while (--count);
}
