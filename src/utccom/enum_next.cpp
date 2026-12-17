// The Next method of the external-filenames enumerator (utccom.obj).
struct CEnumExternalFilenames {
    void *inner;
    struct XEnumExternalFilenames {
        virtual long __stdcall Next(unsigned long, unsigned short **, unsigned long *);
    };
};

// @ 0x102247b0 open regalloc: the original uses ecx for this and edx for the this-slot address
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Next(
    unsigned long n, unsigned short **names, unsigned long *more)
{
    void **inner = (void **)((char *)this + 4);
    XEnumExternalFilenames *selfptr = this;
    void ***vt = (void ***)inner;
    void **slot = (void **)&selfptr;
    return ((long (__stdcall *)(void **, unsigned long, unsigned short **, unsigned long *))(*vt)[3])
        (slot, n, names, more);
}
