// loadui.obj: load a library from a semicolon-separated search path.

struct HINSTANCE__ {};

extern const unsigned short g_1003d350[];
HINSTANCE__ *__fastcall LoadUILibrary(unsigned short *a, unsigned short *b, unsigned c, HINSTANCE__ **d, unsigned short *e, int f, void *g);

// @ 0x102233d0 open other: the original duplicates an environment string with _wdupenv_s, walks it semicolon by semicolon calling LoadUILibrary, then frees the buffer; reproducing the exact 236-byte body needs the precise calling convention and stack layout.
HINSTANCE__ *__fastcall LoadSearchPath(unsigned short *path, unsigned flags)
{
    (void)path;
    (void)flags;
    return 0;
}
