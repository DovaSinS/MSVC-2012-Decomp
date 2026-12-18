// Query the current inlining state.
class WvmTCStateRec {
public:
    int state;
    WvmTCStateRec *previous;
};
extern __declspec(thread) WvmTCStateRec *tls_129a0;

// @ 0x101f9ea0 forced 0,2,3,1
int __fastcall WvmTCState(void)
{
    WvmTCStateRec *p = tls_129a0;
    if (!p)
        return 0xffffffff;
    return p->state;
}

struct TryNest {
    TryNest *previous;
};
struct CommonEHState {
    int field_0;
    int state;
};
extern __declspec(thread) TryNest *tls_1299c;
extern __declspec(thread) CommonEHState *tls_1298c;
extern __declspec(thread) int tls_dd48;

// @ 0x10182e60 exact
void WvmPopTCState()
{
    tls_129a0 = tls_129a0->previous;
}

// @ 0x10182fa0 exact
void WvmPopTryNest()
{
    tls_1299c = tls_1299c->previous;
}

// @ 0x10183db0 exact
int ComEHState()
{
    return tls_1298c ? tls_1298c->state : tls_dd48;
}
