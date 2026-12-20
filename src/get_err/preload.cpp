// build: ltcg /Ob1 /EHs-c- /Oy
struct _message {
    unsigned id;
    unsigned short *text;
};
extern _message __MSGTAB[];
extern int g_103f989c;
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *ErrorReportingLock;
class AutoWriteLock {
    rwlock *lock;
    bool owned;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (owned) lock->Release(); }
};
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), owned(true)
{
    lock->AcquireExclusive();
}
unsigned short *get_msg(int, int);
unsigned short *p2wcsdup(const unsigned short *);

// @ 0x100f7950 open 67% frame: original aligns esp to eight; even with alignment LTCG specializes the lock argument and passes a second argument to get_msg
void preload_msgs()
{
    AutoWriteLock guard(ErrorReportingLock, 0, 0);
    if (!g_103f989c) {
        g_103f989c = 1;
        for (_message *entry = __MSGTAB; entry->id; ++entry) {
            unsigned short *message = get_msg(entry->id, 0);
            if (message)
                entry->text = p2wcsdup(message);
        }
    }
}
