// build: /O2 /Oy
// The intrinsic HLSL include handler's IUnknown implementation.
struct rwlock;
extern rwlock *global_symtab_lock;
struct DpcmiHandle {
    void *field_0;
    void (__cdecl *field_4)(void *, void *);
};
struct InitDpcmiHandle;

template<class T, rwlock *&Lock, class Init>
struct SingletonPtr {
    operator T();
};

struct IntrinsicsIncludeHandler {
    void *field_0;
    void *field_4;
    void *field_8;

    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    bool Init();
};

// (also written as 0x1022acb0 in src/p2dpc/com.cpp, exact there; that one counts)
unsigned long __stdcall IntrinsicsIncludeHandler::AddRef() { return 2; }

// (also written as 0x102365f0 in src/p2dpc/com.cpp, exact there; that one counts)
unsigned long __stdcall IntrinsicsIncludeHandler::Release() { return 1; }

// @ 0x10234400 open other: the original uses a different field layout for the include handler and calls the callback through a vtable pointer, this build calls a plain function pointer
bool IntrinsicsIncludeHandler::Init()
{
    SingletonPtr<DpcmiHandle *, global_symtab_lock, InitDpcmiHandle> handle;
    DpcmiHandle *h = handle;
    h->field_4(&field_4, &field_8);
    return true;
}
