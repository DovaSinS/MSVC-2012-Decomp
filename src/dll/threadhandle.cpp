extern "C" __declspec(dllimport) void *__stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) void *__stdcall GetCurrentThread();
extern "C" __declspec(dllimport) int __stdcall DuplicateHandle(void *fromProcess, void *from, void *toProcess, void **to,
                                                               unsigned long access, int inherit, unsigned long options);

// A handle of the current thread that other threads can use, or 0.
// @ 0x101b0f40 exact
void *GetCurrentThreadRealHandle()
{
    void *handle;
    void *process = GetCurrentProcess();
    void *thread = GetCurrentThread();
    if (!DuplicateHandle(process, thread, process, &handle, 0, 1, 2))
        return 0;
    return handle;
}
