// Console detection.
struct _iobuf { char filler[0x20]; };
int __fastcall IsConsoleInternal(_iobuf *);
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func(void);

extern int g_103f3894;
extern volatile int g_103f389c;

// @ 0x101e7c30 open other: one byte: the build writes the stack temp with mov, the original with xchg
int __fastcall IsStdoutConsole()
{
    volatile int r;
    if (!g_103f3894) {
        int t = IsConsoleInternal(__iob_func() + 1);
        g_103f389c = t;
        r = t;
        g_103f3894 = 1;
    }
    return g_103f389c;
}
