// One-word global initialisers from wpautl.obj. The address-named globals
// have no public names, so they carry their addresses; the wrapped globals
// have public names, and the functions carry their addresses.
class ValidateNoWorkerAccess {};
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagBV;
struct tagSSRTREE;
extern int g_103f988c, g_103f9880, g_103f9884, g_103f9888;
extern volatile int g_103f987c;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaDynInitializerSideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;

// @ 0x102952d0 exact
void sub_102952d0()
{
    g_103f988c = 0x5008;
}

// @ 0x102952e0 exact
void sub_102952e0()
{
    g_103f9880 = 0x1004;
}

// @ 0x102952f0 exact
void sub_102952f0()
{
    g_103f9884 = 0x1008;
}

// @ 0x10295300 exact
void sub_10295300()
{
    g_103f9888 = 0x2008;
}

// @ 0x10295310 exact
void sub_10295310()
{
    WpaDynInitializerSideEffect.value = 0;
}

// @ 0x10295320 exact
void sub_10295320()
{
    WpaInitializedTrackableGlobals.value = 0;
}

// @ 0x10295330 exact
void sub_10295330()
{
    WpaModConservativeSummarySideEffect.value = 0;
}

// @ 0x10295340 exact
void sub_10295340()
{
    WpaRefConservativeSummarySideEffect.value = 0;
}

// @ 0x10295350 exact
void sub_10295350()
{
    g_103f987c = 0;
}
