// Shader descriptor helpers.
extern unsigned int __fastcall sub_102342d0();
extern char *__fastcall getmem(unsigned pool, unsigned size);

class ShaderDescriptor {
    static unsigned int __fastcall GetDescriptorSize(unsigned int kind);
    void Init();
    friend void *__cdecl sub_1022c930();
};

struct Desc { char bytes[0x40]; };

// @ 0x10234110 open regalloc: the original uses esi/edi for the kind and result, this build uses esi/edx
unsigned int __fastcall sub_10234110(unsigned int kind)
{
    Desc *d = (Desc *)sub_102342d0();
    unsigned int size = kind * 4 + 0x24;
    if (*(int *)((char *)d + 0x20))
        size += kind * 4;
    return size;
}

// @ 0x1022c930 exact
void *__cdecl sub_1022c930()
{
    Desc *d = (Desc *)sub_102342d0();
    unsigned int size = ShaderDescriptor::GetDescriptorSize(*(unsigned int *)((char *)d + 0x3c));
    ShaderDescriptor *p = (ShaderDescriptor *)getmem(0, size);
    p->Init();
    return p;
}
