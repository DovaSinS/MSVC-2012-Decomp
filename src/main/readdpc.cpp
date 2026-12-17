// Read and process a DPC invocation (820-byte pass pipeline).
struct tagFUNC;
struct tagSYMBOL;
void __fastcall ModStartFunction(void *);
void __fastcall startproc(void *);
extern int AbortInProgress;
void __fastcall ExitPass(int);
extern int FWvmSafe;
extern char g_100287c0;
void __cdecl assert(char const *, int);

// @ 0x101d4620 open other: long pass pipeline with many globals; source shape not recovered
tagFUNC *__fastcall sub_101d4620(tagFUNC *func, tagSYMBOL *sym)
{
    ModStartFunction(func);
    startproc(func);
    if (AbortInProgress)
        ExitPass(0x80);
    return func;
}
