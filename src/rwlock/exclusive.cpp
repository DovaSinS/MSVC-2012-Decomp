extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **lock);
class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
    void AcquireExclusive();
};

// Takes the lock for writing. The thread that holds it can take it again; the count is negative meanwhile.
// @ 0x101188c0 exact
void rwlock::AcquireExclusive()
{
    unsigned long thread = GetCurrentThreadId();
    if (owner != thread) {
        AcquireSRWLockExclusive(&lock);
        owner = thread;
    }
    count--;
}
