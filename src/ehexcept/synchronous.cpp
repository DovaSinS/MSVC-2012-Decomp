struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
extern __declspec(thread) int tls_123f4, tls_db34;
int EhSyncWalk(tagFUNC *, int);

// @ 0x100996c0 open 78% layout: order 0,1,4,6,5,2,3 still shares the final return and moves ecx before incrementing edx
void EhSynchronousCleanup(tagFUNC *func)
{
    if ((func->flags & 0x200000) &&
        (!tls_123f4 || (func->flags & 0x20) || !tls_db34) &&
        EhSyncWalk(func, 0))
        EhSyncWalk(func, 1);
}
