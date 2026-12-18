class rwlock;
template <class T> void HeapDelete(T *p);
extern rwlock *global_symtab_lock;
extern rwlock *SsrMapLock;
extern rwlock *ErrorReportingLock;
extern rwlock *DbLogOutputLock;
extern rwlock *ListingBufferSpillLock;
extern rwlock *LtcgNonICFCandidateLock;

// Frees the process-wide locks.
// @ 0x100fb580 exact
void destroy_locks()
{
    HeapDelete(global_symtab_lock);
    HeapDelete(SsrMapLock);
    HeapDelete(ErrorReportingLock);
    HeapDelete(DbLogOutputLock);
    HeapDelete(ListingBufferSpillLock);
    HeapDelete(LtcgNonICFCandidateLock);
}
