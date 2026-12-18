struct tagFUNC;
struct tagTUPLIST;
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *);
int __fastcall PpSsaStKillDead(tagFUNC *, tagTUPLIST *);

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

// @ 0x1007cec0 open regalloc: the original keeps ecx = func and esi = tls across both calls and tests the loop count at the top; the build reloads func into edi and moves the count test to the bottom.
void __fastcall PpSsaDeadStores(tagFUNC *func)
{
    unsigned &count = *(unsigned *)&tls_0[0xdc50];
    int &flag = *(int *)&tls_0[0x11cc8];
    while (count < 0x7d0) {
        flag = 0;
        tagTUPLIST *list = PpSsaStCollectCandidates(func);
        if (!list)
            return;
        if (!PpSsaStKillDead(func, list))
            return;
    }
}
