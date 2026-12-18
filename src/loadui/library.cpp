// loadui.obj: load a UI library, with an optional search-path callback.

struct HINSTANCE__ {};

// @ 0x102234c0 open other: the original is a 1500-byte loader handling normal, resource-only and search-path loads; reproducing it needs the full VCUtil helper structure and calling conventions.
namespace VCUtil {
long __fastcall LoadUILibrary(const unsigned short *a, const unsigned short *b, unsigned long c, HINSTANCE__ **d, unsigned short *e, unsigned f, unsigned short *h, unsigned short *(__fastcall *g)(unsigned short *, unsigned short *))
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h;
    return 0;
}
}
