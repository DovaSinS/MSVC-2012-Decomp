// Tear down the global optimiser's pools and thread state at the end of a function.
struct tagFUNC;

enum tagMEMPOOL { POOL_GOPTLIST = 6 };
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall HshTerm(tagFUNC *f);

extern __declspec(thread) volatile int tls_114c8;
extern __declspec(thread) volatile int tls_dd3c;
extern __declspec(thread) volatile int tls_dd40;
extern __declspec(thread) volatile int tls_de7c;

// @ 0x1009b6a0 exact
void __fastcall GoptTermFunc(tagFUNC *f)
{
    freemem((tagMEMPOOL)12);
    freemem((tagMEMPOOL)9);
    freemem(POOL_GOPTLIST);
    tls_114c8 = 0, tls_dd3c = 0, tls_dd40 = 1, tls_de7c = 0;
    HshTerm(f);
}
