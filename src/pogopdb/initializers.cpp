// One-word global initialisers from pogopdb.obj: each clears the global
// it names. The functions carry their addresses; the AccessControlled
// globals have public names.
extern volatile int g_103fa248, g_103fa254, g_103fa244, g_103fa250, g_103fa24c;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;

// @ 0x10296090 exact
void sub_10296090()
{
    g_103fa248 = 0;
}

// @ 0x102960a0 exact
void sub_102960a0()
{
    g_103fa254 = 0;
}

// @ 0x102960b0 exact
void sub_102960b0()
{
    g_103fa244 = 0;
}

// @ 0x102960c0 exact
void sub_102960c0()
{
    g_103fa250 = 0;
}

// @ 0x102960d0 exact
void sub_102960d0()
{
    PogoPGDName.value = 0;
}

// @ 0x102960e0 exact
void sub_102960e0()
{
    PogoUsingSweepDataOrPGCSpaceOverflowed.value = 0;
}

// @ 0x102960f0 exact
void sub_102960f0()
{
    g_103fa24c = 0;
}
