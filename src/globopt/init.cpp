// Set-up and tear-down of the global optimiser's per-function state.
struct tagFUNC;

enum tagMEMPOOL { MPOOL_12 = 0xc, MPOOL_9 = 9, MPOOL_6 = 6 };
void __fastcall freemem(tagMEMPOOL);
void __fastcall GdfInitFunc(tagFUNC *fn);

extern __declspec(thread) unsigned char tls_0[0x11500];

// @ 0x10187d50 open frame: the original saves fn in an extra push ecx/pop ecx home slot; the build keeps it only in edi
void __fastcall GoptInitFunc(tagFUNC *fn)
{
    tagFUNC **home = &fn;
    freemem(MPOOL_12);
    freemem(MPOOL_9);
    freemem(MPOOL_6);
    *(int *)&tls_0[0x114c8] = 1;
    *(int *)&tls_0[0xdd3c] = 1;
    *(int *)&tls_0[0xdd40] = 0;
    GdfInitFunc(*home);
    tls_0[0xde50] = 0;
    tls_0[0xde65] = 0;
    *(int *)&tls_0[0xde34] = -1;
    tls_0[0xde61] = 1;
}
