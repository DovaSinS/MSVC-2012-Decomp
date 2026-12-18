// Enumeration helpers for external filenames.
namespace CEnumExternalFilenames {
struct EnumData {
    void *vtable;
    wchar_t *names;
    int field_14;
    int limit;
    int index;
    int field_8;
    int field_4;
    virtual void dummy();
};
struct IEnum {
    virtual long __stdcall Skip(unsigned long);
};
struct XEnumExternalFilenames2 : EnumData, IEnum {
    long __stdcall Skip(unsigned long);
};

// @ 0x10224b70 open regalloc: same code, but the compiler puts n in edx/this in ecx/i in eax; the original has n in ecx/this in eax/i in edx
long __stdcall XEnumExternalFilenames2::Skip(unsigned long n)
{
    if (!n)
        return 0;
    while (n--) {
        int i = index;
        if (i >= limit)
            break;
        wchar_t *p = names;
        i += 2;
        for (;;) {
            index = i;
            if (p[i] == 0)
                break;
            ++i;
        }
        ++index;
    }
    return 0;
}
}
