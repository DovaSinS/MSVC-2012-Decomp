// One-time initialization of the machine-dependent state.
extern int g_10018770;
extern int g_1003f1c8;
extern "C++" int __fastcall libname(int, int, int, int);

struct InitRoot {
    char gap_e8[0xe8];
    int flags_e8;                                   // +0xe8
};
struct InitTable {
    char gap_394[0x394];
    int flags_394;                                  // +0x394
    int flags_398;                                  // +0x398
};
struct InitTls {
    char gap_850[0x850];
    InitTable *table;                               // +0x850
    char gap_dccc[0xdccc - 0x850 - 4];
    InitRoot *root;                                 // +0xdccc
    char gap_dcf0[0xdcf0 - 0xdccc - 4];
    unsigned char initialized;                      // +0xdcf0
};
extern __declspec(thread) InitTls tls_0;

// @ 0x1011d730 open other: the cold libname call and the flags tests are ordered differently in the original
void __fastcall initMD()
{
    if (tls_0.initialized) {
        InitTable *p = tls_0.table;
        int v = p->flags_398;
        if (((v >> 1) & 1) == 0)
            libname(g_10018770, 1, 4, 1);
        else if (!(v & 1) && (p->flags_394 & 0x40000))
            libname(g_10018770, 1, 4, 1);
    } else if (tls_0.root->flags_e8 & 0x800000) {
        libname(g_1003f1c8, 1, 4, 1);
    }
}
