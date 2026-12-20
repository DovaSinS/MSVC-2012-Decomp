// CMemoryIStream::Read, moved from dpcdbg/memory_stream.cpp (built /O2 there): its code has the size forms
// (`and [eax], 0`, `xor eax, eax / inc eax`), so it is built with the default options here.
struct IStream;
struct _GUID;
struct tagSTATSTG;
union _ULARGE_INTEGER {
    struct { unsigned long low, high; } part;
    unsigned __int64 QuadPart;
};

extern "C" void __cdecl memcpy(void *, const void *, unsigned);

struct CMemoryIStream {
    virtual long __stdcall QueryInterface(const _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Read(void *, unsigned long, unsigned long *);
    virtual long __stdcall Write(const void *, unsigned long, unsigned long *);
    virtual long __stdcall Commit(unsigned long);
    virtual long __stdcall Revert();
    virtual long __stdcall Stat(tagSTATSTG *, unsigned long);
    virtual long __stdcall Clone(IStream **);
    virtual long __stdcall SetSize(_ULARGE_INTEGER);

    unsigned size;                 // +4: bytes in the buffer
    char *data;                    // +8: the buffer
    unsigned position;             // +c: bytes read so far
    unsigned refcount;             // +10
};

// @ 0x1023fb80 forced 0,1,2,3,4,8,5,6,7,9,10,11,12
long __stdcall CMemoryIStream::Read(void *buf, unsigned long count, unsigned long *read)
{
    unsigned long n = size - position;
    if (n < count) {
        if (read)
            *read = 0;
        return 1;
    }
    if (position < size) {
        if (n > count)
            n = count;
        memcpy(buf, data + position, n);
    } else {
        n = 0;
    }
    position += n;
    if (read)
        *read = n;
    return n != count;
}
