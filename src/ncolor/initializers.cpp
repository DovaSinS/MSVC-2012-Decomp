// One-word global initialisers from ncolor.obj. The functions carry their
// addresses; NColPhysregOverlapsBvs has a public name.
struct tagBV;
class rwlock;
extern rwlock *global_symtab_lock;
typedef rwlock *rwlock_ptr;
class InitNColPhsyregOverlapsBvs {};
template <class T, rwlock_ptr &Lock, class Init> class SingletonPtr {
public:
    volatile T value;
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;
extern int g_103fa320, g_103fa314, g_103fa318, g_103fa31c;

// @ 0x102963d0 exact
void sub_102963d0()
{
    NColPhysregOverlapsBvs.value = 0;
}

// @ 0x102963e0 exact
void sub_102963e0()
{
    g_103fa320 = 0x8000;
}

// @ 0x102963f0 exact
void sub_102963f0()
{
    g_103fa314 = 0xc020;
}

// @ 0x10296400 exact
void sub_10296400()
{
    g_103fa318 = 0xd020;
}

// @ 0x10296410 exact
void sub_10296410()
{
    g_103fa31c = 0xe020;
}
