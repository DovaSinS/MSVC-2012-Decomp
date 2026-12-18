// Pool array allocations of DPC helper objects.
char *__fastcall getmem(unsigned pool, unsigned size);

void *__fastcall operator new[](unsigned size)
{
    return getmem(0, size);
}

template <int N, class T>
T *__fastcall AllocateArray(unsigned n)
{
    return new T[n];
}

// @ 0x102269c0 exact
template unsigned short *__fastcall AllocateArray<0, unsigned short>(unsigned);

// @ 0x102269e0 exact
template unsigned int *__fastcall AllocateArray<0, unsigned int>(unsigned);
