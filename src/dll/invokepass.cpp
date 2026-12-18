// Invoking a compiler pass over wide character arguments.

extern "C" void __stdcall SEH_prolog4(unsigned long, void *);
extern "C" void __stdcall SEH_epilog4();
extern long DoStartupInits();
extern long context_main(void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetACP();
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned long, unsigned long, const char *, int, unsigned short *, int);
extern void *g_102e09b8;
extern const char *g_10027a10;
extern void assert(unsigned long, unsigned long, unsigned long);

struct ExceptionRecord {
    unsigned long code, flags;
    void *record, *context;
};

// @ 0x101c0d20 open frame: SEH prologue/epilogue and 64-bit-wide allocation sequences differ from the original
extern "C" long __stdcall InvokeCompilerPass(unsigned long count, char **argv, void *reserved)
{
    SEH_prolog4(0x28, g_102e09b8);
    long status = DoStartupInits();
    if (status)
        return status;
    return context_main(0, count);
}
