// Does one tup reach another? Tups in the same block need the intra-block picture too.
extern __declspec(thread) unsigned *tls_f650;       // tup -> block
extern __declspec(thread) unsigned *tls_f670;       // tup -> next tup that may follow it in its block, or 0

int NColBlReachesBl(unsigned, unsigned);

// @ 0x100c9ff0 forced 0,1,2,3,5,4
int NColPointReachesPoint(unsigned from, unsigned to)
{
    unsigned b1 = tls_f650[from];
    unsigned b2 = tls_f650[to];
    if (b1 != b2)
        return NColBlReachesBl(b1, b2);
    if (from < to)
        return 1;
    return tls_f670[from] != 0;
}
