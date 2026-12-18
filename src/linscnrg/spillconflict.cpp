struct tagLSRAPRIQ;
struct tagLSRAINTERVAL {
    char field_0[0x14];
    unsigned long priqIndex;
};
tagLSRAINTERVAL *LsraPriQDeleteItem(tagLSRAPRIQ *q, unsigned long index);
void LsraSpillInterval(tagLSRAINTERVAL *a, tagLSRAINTERVAL *b, tagLSRAPRIQ *q);

// Spills the active interval that stands in the way of `interval`.
// @ 0x101968c0 exact
void LsraSpillConflictingInterval(tagLSRAPRIQ *active, tagLSRAINTERVAL *interval, tagLSRAPRIQ *q)
{
    tagLSRAINTERVAL *victim = LsraPriQDeleteItem(active, interval->priqIndex);
    LsraSpillInterval(victim, interval, q);
}
