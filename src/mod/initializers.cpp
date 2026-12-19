// One-word global initialisers from mod.obj: each stores one word to the
// global it names. The functions carry their addresses.
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
extern volatile int g_103e81b8, g_103e81b4, g_103e81ac, g_103e81b0, g_103e81a8;
extern volatile int g_103e81a0;

// @ 0x10284820 exact
void sub_10284820()
{
    L2Key.value = 0xffffffff;
}

// @ 0x10284830 exact
void sub_10284830()
{
    g_103e81b8 = 0;
}

// @ 0x10284840 exact
void sub_10284840()
{
    g_103e81b4 = 0;
}

// @ 0x10284850 exact
void sub_10284850()
{
    g_103e81ac = 0;
}

// @ 0x10284860 exact
void sub_10284860()
{
    g_103e81b0 = 0;
}

// @ 0x10284870 exact
void sub_10284870()
{
    g_103e81a8 = 0;
}

// @ 0x10284880 exact
void sub_10284880()
{
    g_103e81a0 = 0;
}
