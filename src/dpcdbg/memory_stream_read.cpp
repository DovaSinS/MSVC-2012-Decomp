// The read side of the in-memory IStream. These two functions take the
// size-optimised zero store (and [mem], 0), so they live without the
// /O2 build line that memory_stream.cpp's other functions match under.
struct IStream;
struct _GUID { unsigned long a, b, c; unsigned char d[8]; };
union _ULARGE_INTEGER {
    struct { unsigned long low, high; } part;
    unsigned __int64 QuadPart;
};

extern "C" void __cdecl memcpy(void *, const void *, unsigned);
extern "C" const _GUID IID_IStream;
extern "C" const _GUID IID_IUnknown;
extern "C" long __fastcall IsEqualGUID(const _GUID &, const _GUID &);

struct CMemoryIStream {
    virtual long __stdcall QueryInterface(const _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall Read(void *, unsigned long, unsigned long *);

    unsigned size;                 // +4: bytes in the buffer
    char *data;                    // +8: the buffer
    unsigned position;             // +c: bytes read so far
    unsigned refcount;             // +10
};

