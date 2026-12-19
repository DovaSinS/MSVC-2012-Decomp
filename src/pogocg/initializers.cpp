// One-word global initialisers from pogocg.obj: each clears the global
// it names. Neither the functions nor the globals have public names, so
// they carry their addresses.
extern volatile int g_103fa21c, g_103fa200, g_103fa204, g_103fa208;
extern volatile int g_103fa210, g_103fa214, g_103fa218, g_103fa20c;

// @ 0x10295fa0 exact
void sub_10295fa0()
{
    g_103fa21c = 0;
}

// @ 0x10295fb0 exact
void sub_10295fb0()
{
    g_103fa200 = 0;
}

// @ 0x10295fc0 exact
void sub_10295fc0()
{
    g_103fa204 = 0;
}

// @ 0x10295fd0 exact
void sub_10295fd0()
{
    g_103fa208 = 0;
}

// @ 0x10295fe0 exact
void sub_10295fe0()
{
    g_103fa210 = 0;
    g_103fa214 = 0;
}

// @ 0x10296000 exact
void sub_10296000()
{
    g_103fa218 = 0;
}

// @ 0x10296010 exact
void sub_10296010()
{
    g_103fa20c = 0;
}
