// Aborting the current compiler pass.

extern "C" __declspec(dllimport) void *__stdcall CreateEventW(void *, int, int, const unsigned short *);
extern "C" __declspec(dllimport) unsigned long __stdcall QueueUserAPC(void *, void *, void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" void __fastcall WriteMessage(const char *);
extern void HardTerminate();
extern void __fastcall AbortCompileAPC(void *);
extern unsigned long *AbortInProgress;
extern "C" long _InterlockedOr(volatile long *, long);
extern void *g_103e7080;
extern void *MainThread;
extern const char *g_10027a64, *g_10027a9c, *g_10027a88;

// @ 0x101c0c00 open regalloc: the build moves the AbortInProgress load to the top and uses edi for the loop counter where the original uses esi
extern "C" void __stdcall AbortCompilerPass(unsigned long code)
{
    unsigned long result = 1;
    if (_InterlockedOr((volatile long *)AbortInProgress, result))
        return;
    g_103e7080 = CreateEventW(0, 0, 1, 0);
    if (!g_103e7080)
        HardTerminate();
    if (!QueueUserAPC((void *)AbortCompileAPC, MainThread, 0))
        return;
    int i = 0;
    while (i < 10) {
        result = WaitForSingleObject(g_103e7080, 400);
        WriteMessage(g_10027a64);
        if (result == 0x102) {
            WriteMessage(g_10027a9c);
            result = WaitForSingleObject(g_103e7080, 200);
        }
        ++i;
    }
    WriteMessage(g_10027a88);
    if (result)
        HardTerminate();
}
