// The current inlining state and enclosing try stack.
#include "tuple.h"
char *getmem(unsigned, unsigned);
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
    Tuple *start;
};
struct CommonEHState {
    int field_0;
    int state;
};
extern __declspec(thread) TryNest *tls_1299c;
extern __declspec(thread) CommonEHState *tls_1298c;
extern __declspec(thread) int tls_dd48;

// @ 0x10183030 exact
void WvmNewTryNest(Tuple *start)
{
    TryNest *nest = (TryNest *)getmem(8, sizeof(TryNest));
    nest->previous = tls_1299c;
    tls_1299c = nest;
    nest->start = start;
}

// @ 0x10182e80 exact
void WvmPushTCState(int state)
{
    WvmTCStateRec *entry = (WvmTCStateRec *)getmem(8, sizeof(WvmTCStateRec));
    entry->state = state;
    entry->previous = tls_129a0;
    tls_129a0 = entry;
}

struct StateChange {
    char field_0[8];
    int state;
};

// @ 0x10182e00 forced 0,1,2,3,5,8,9,10,11,6,7,4; reg state ebx; reg changed edi
int WvmEhgPropagateEhStateTup(Tuple *t, int state)
{
    int changed = 0;
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x581 || t->opcode == 0x57a)
            state = ((StateChange *)t->field_3c)->state;
        if (t->field_2c != state) {
            if (t->field_2c > state)
                break;
            t->field_2c = state;
            changed = 1;
        }
        if (!Tuple::HasFallThrough(t))
            break;
    }
    return changed;
}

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
