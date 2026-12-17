class Tuple;
struct ptrInfo {
    int field_0, field_4;
    int field_10;
    int field_20;
    int pad[3];
    int field_30;
    int field_34;
};
extern void *g_103fa598;

struct DPCCodeEmitter {
    int pad[0xd8 / 4];
    int field_d8;
protected:
    template <int N> void __thiscall GenReadWrite(int, unsigned, const ptrInfo &, Tuple *);
    int __thiscall UseDwordType(int);
    void __thiscall GenWriteDword(void *, int, void *, int);
    void __thiscall GenWriteDouble(Tuple *, int, int, int);
    void __thiscall GenWriteMultibyte(Tuple *, int, int);
};

// @ 0x10227f50 open regalloc: original keeps this in edi and caches pointers in ebx/esi; this build uses different registers.
template <int N>
void __thiscall DPCCodeEmitter::GenReadWrite(int a, unsigned size, const ptrInfo &p, Tuple *t)
{
    int base = ((int *)t)[0x34 / 4];
    Tuple *src = (Tuple *)((int *)t)[0x30 / 4];
    int mask = *(int *)((char *)base + 0x30);
    if (UseDwordType(mask)) {
        void *val = size <= (unsigned)field_d8 ? g_103fa598 : *(void **)((char *)((int *)&p)[0x20 / 4]);
        GenWriteDword(val, (int)src, (void *)mask, (int)p.field_0);
        return;
    }
    if (*(int *)((char *)src + 0x10) == 0x5008)
        GenWriteDouble(src, 0, 0, (int)base);
    else
        GenWriteMultibyte(src, (int)base, (int)p.field_0);
}

template void __thiscall DPCCodeEmitter::GenReadWrite<0>(int, unsigned, const ptrInfo &, Tuple *);
