// Singleton SSE constants in misc.obj.
// build: ltcg /EHs-c-
#include "fleet/tuple_s057.h"

class rwlock {
public:
    void Release();                                 // ?Release@rwlock@@QAEXXZ
};
extern rwlock *global_symtab_lock;
extern rwlock *g_10304f4c;                          // global_symtab_lock at 0x10304f4c
typedef rwlock *rwlock_ptr;

struct AutoWriteLock {
    rwlock *lock;                                   // 0
    char owned;                                     // 4
    AutoWriteLock(rwlock *l, char *file, int line);
    ~AutoWriteLock() { if (owned) lock->Release(); }
};

extern tagSYMBOL *MscCreateSpecialSSEConstant(int dead, int count, unsigned char a, unsigned char b, unsigned char c);

extern void *g_103e7ff8;                            // SSEAbsDoubleMask256
extern void *g_103e7ffc;                            // SSEAbsFloatMask256
extern void *g_103e8000;                            // SSEAllOnesMask256
extern void *g_103e7fec;                            // SSEAllOnesMask
extern void *g_103e7ff0;                            // MscSSENegDoubleMask256
extern void *g_103e7ff4;                            // MscSSENegFloatMask256

class InitSSEConstantAbsDoubleMask256 {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x20, 8, 0xff, 0x7f); }
};
class InitSSEConstantAbsFloatMask256 {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x20, 4, 0xff, 0x7f); }
};
class InitSSEConstantAllOnesMask256 {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x20, 8, 0xff, 0xff); }
};
class InitSSEConstantAllOnesMask {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x10, 8, 0xff, 0xff); }
};
class InitSSEConstantNegDoubleMask256 {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x20, 8, 0, 0x80); }
};
class InitSSEConstantNegFloatMask256 {
public:
    static tagSYMBOL *create() { return MscCreateSpecialSSEConstant(0, 0x20, 4, 0, 0x80); }
};

template <class T, rwlock_ptr &Lock, class Init> struct SingletonPtr {
    operator T();
};

// @ 0x101d5320 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place, and inlines the dead-argument call differently
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256>::operator tagSYMBOL *()
{
    volatile tagSYMBOL **slot = (volatile tagSYMBOL **)&g_103e7ff8;
    if (!*slot) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*slot)
            *slot = InitSSEConstantAbsDoubleMask256::create();
    }
    return (tagSYMBOL *)*slot;
}

// @ 0x101d5380 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256>::operator tagSYMBOL *()
{
    if (!*(tagSYMBOL **)&g_103e7ffc) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*(tagSYMBOL **)&g_103e7ffc)
            *(tagSYMBOL **)&g_103e7ffc = InitSSEConstantAbsFloatMask256::create();
    }
    return *(tagSYMBOL **)&g_103e7ffc;
}

// @ 0x101d53e0 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256>::operator tagSYMBOL *()
{
    if (!*(tagSYMBOL **)&g_103e8000) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*(tagSYMBOL **)&g_103e8000)
            *(tagSYMBOL **)&g_103e8000 = InitSSEConstantAllOnesMask256::create();
    }
    return *(tagSYMBOL **)&g_103e8000;
}

// @ 0x101d5440 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask>::operator tagSYMBOL *()
{
    if (!*(tagSYMBOL **)&g_103e7fec) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*(tagSYMBOL **)&g_103e7fec)
            *(tagSYMBOL **)&g_103e7fec = InitSSEConstantAllOnesMask::create();
    }
    return *(tagSYMBOL **)&g_103e7fec;
}

// @ 0x101d54a0 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256>::operator tagSYMBOL *()
{
    if (!*(tagSYMBOL **)&g_103e7ff0) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*(tagSYMBOL **)&g_103e7ff0)
            *(tagSYMBOL **)&g_103e7ff0 = InitSSEConstantNegDoubleMask256::create();
    }
    return *(tagSYMBOL **)&g_103e7ff0;
}

// @ 0x101d5500 open other: the compiler loads the singleton slot into eax and tests it; the original compares the global in place
template <> SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256>::operator tagSYMBOL *()
{
    if (!*(tagSYMBOL **)&g_103e7ff4) {
        AutoWriteLock lock(g_10304f4c, 0, 0);
        if (!*(tagSYMBOL **)&g_103e7ff4)
            *(tagSYMBOL **)&g_103e7ff4 = InitSSEConstantNegFloatMask256::create();
    }
    return *(tagSYMBOL **)&g_103e7ff4;
}
