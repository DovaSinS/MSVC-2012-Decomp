// The lazily initialised pointer to the physical-register overlap bit vectors.
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
public:
    rwlock *m_lock;                                 // 0x0
    bool locked;                                    // 0x4
    AutoWriteLock(rwlock *, char *, int);
};

struct tagBV;
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

tagBV **volatile NColPhysregOverlapsBvs;

template<class T, rwlock *&Lock, class Init>
struct SingletonPtr {
    operator T();
};

// @ 0x101080a0 open regalloc: the original uses ecx as the zero register for the two lock arguments and compares the global with an immediate; this build uses esi for that value. The lazy-init flow and the two loads of the volatile global agree.
template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!NColPhysregOverlapsBvs) {
        AutoWriteLock lock(Lock, 0, 0);
        if (!NColPhysregOverlapsBvs)
            NColPhysregOverlapsBvs = Init::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs;
}

template struct SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs>;
