// build: /Ob1
#include "imeta_scope.h"

struct ICLRMetaHost : IMetaUnknown {};
struct HINSTANCE__;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__ *);
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(volatile long *, long);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

extern IMetaUnknown *g_103f9984;
extern HINSTANCE__ *g_103f9988;
extern IMetaUnknown *g_103fa950;

// @ 0x101b35a0 exact
void IMetaUnloadALink()
{
    g_103f9984->Release();
    g_103f9984 = 0;
    FreeLibrary(g_103f9988);
}

// @ 0x101b3580 exact
void IMetaReleaseDispenserAndAlink()
{
    IMetaUnloadALink();
    g_103fa950->Release();
    g_103fa950 = 0;
}

namespace LegacyActivationShim {
namespace Util {

struct RuntimeInfo {
    IMetaUnknown *runtime;
    void Release();
};

// @ 0x101adab0 exact
void RuntimeInfo::Release()
{
    if (runtime) {
        runtime->Release();
        runtime = 0;
    }
}

template<class T> __forceinline void DoNothingHelper(T &) {}
template<class T> __forceinline void ReleaseHelper(T &value) { value->Release(); }
__forceinline void FreeLibraryHelper(HINSTANCE__ *&module) { FreeLibrary(module); }

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class Holder {
    T value;
    bool assigned;
    bool suppressed;
public:
    Holder(const T &initial);
    void Assign(const T &next);
    void Release();
};

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
Holder<T, Acquire, Drop>::Holder(const T &initial) : assigned(false), suppressed(false)
{
    Assign(initial);
}

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
void Holder<T, Acquire, Drop>::Assign(const T &next)
{
    Release();
    value = next;
    assigned = true;
    Acquire(value);
}

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
void Holder<T, Acquire, Drop>::Release()
{
    if (assigned) {
        if (!suppressed)
            Drop(value);
        assigned = suppressed = false;
    }
}

class ZeroInitGlobalSpinLock {
    volatile long state;
    static void Lock(ZeroInitGlobalSpinLock *&lock);
    static __forceinline void Unlock(ZeroInitGlobalSpinLock *&lock)
    {
        InterlockedExchange(&lock->state, 0);
    }
public:
    typedef Holder<ZeroInitGlobalSpinLock *, Lock, Unlock> Guard;
};

// @ 0x1013dd00 forced 0,2,3,1
void ZeroInitGlobalSpinLock::Lock(ZeroInitGlobalSpinLock *&lock)
{
    while (InterlockedExchange(&lock->state, 1) == 1)
        SwitchToThread();
}

typedef Holder<ICLRMetaHost *, DoNothingHelper<ICLRMetaHost *>, ReleaseHelper<ICLRMetaHost *> > HostHolder;
typedef Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> LibraryHolder;

// @ 0x1013e3a0 exact
template HostHolder::Holder(ICLRMetaHost *const &);
// @ 0x1013e3c0 exact
template void HostHolder::Assign(ICLRMetaHost *const &);
// @ 0x1013e3e0 forced 0,1,3,4,2
template void HostHolder::Release();

// @ 0x1013e4e0 exact
template LibraryHolder::Holder(HINSTANCE__ *const &);
// @ 0x1013e500 exact
template void LibraryHolder::Assign(HINSTANCE__ *const &);
// @ 0x1013e680 forced 0,1,3,4,2
template void LibraryHolder::Release();

typedef ZeroInitGlobalSpinLock::Guard LockHolder;
// @ 0x1013e2f0 exact
template LockHolder::Holder(ZeroInitGlobalSpinLock *const &);
// @ 0x1013dcd0 exact
template void ZeroInitGlobalSpinLock::Guard::Assign(ZeroInitGlobalSpinLock *const &);
// @ 0x1013e290 exact
template void ZeroInitGlobalSpinLock::Guard::Release();

}
}
