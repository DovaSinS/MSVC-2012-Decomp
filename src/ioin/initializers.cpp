// One-word global initialisers from ioin.obj. The wrapped globals have
// public names, and the functions carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<int (__fastcall *)(void), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;

// @ 0x102953c0 exact
void sub_102953c0()
{
    g_fLowMemForFileMapping.value = 0;
}

// @ 0x102953d0 exact
void sub_102953d0()
{
    g_fRetryOnFileMapFailure.value = 0;
}

// @ 0x102953e0 exact
void sub_102953e0()
{
    pfn_FreeOneMappedFile.value = 0;
}
