// Query the current inlining state.
extern __declspec(thread) class WvmTCStateRec *tls_129a0;

// @ 0x101f9ea0 forced 0,2,3,1
int __fastcall WvmTCState(void)
{
    WvmTCStateRec *p = tls_129a0;
    if (!p)
        return 0xffffffff;
    return *(unsigned int *)p;
}
