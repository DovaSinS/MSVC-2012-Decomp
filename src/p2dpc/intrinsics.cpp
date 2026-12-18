// The intrinsic HLSL include handler's IUnknown implementation.
class rwlock;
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
    SingletonPtr<DpcmiHandle *, global_symtab_lock, InitDpcmiHandle> handle;
    void *field_4;
    void *field_8;

    bool Init();
};

// @ 0x10234400 exact
bool IntrinsicsIncludeHandler::Init()
{
    DpcmiHandle *h = handle;
    h->field_4(&field_4, &field_8);
    return true;
}
