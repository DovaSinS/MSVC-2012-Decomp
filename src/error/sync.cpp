// Synchronising diagnostic output with a mutex.
extern "C" {
__declspec(dllimport) void __stdcall ReleaseMutex(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
}

// Global mutex handle, or null when diagnostics are not serialised.
extern "C" void *g_103f9890;

// @ 0x101ed760 exact
void __cdecl FinishSyncDiagnostic(void)
{
    void *h = g_103f9890;
    if (h)
        ReleaseMutex(h);
}

// @ 0x101ed840 exact
void __cdecl StartSyncDiagnostic(void)
{
    void *h = g_103f9890;
    if (h)
        WaitForSingleObject(h, 0xffffffff);
}
