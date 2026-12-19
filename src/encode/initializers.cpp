// One-word global initialiser from encode.obj: it sets the global it
// names. Neither the function nor the global has a public name, so both
// carry their addresses.
extern int g_103e7350;

// @ 0x10256590 exact
void sub_10256590()
{
    g_103e7350 = 0x8000;
}
