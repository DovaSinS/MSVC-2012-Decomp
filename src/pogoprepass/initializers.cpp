// One-word global initialisers from pogoprepass.obj: each clears the global
// it names. The functions carry their addresses; the AccessControlled
// globals have public names.
// build: /O2 /Oi
extern volatile int g_103fa260;
extern __int64 g_103fa258;
extern "C" void *__cdecl memset(void *, int, unsigned int);
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagPOGODATASET;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDataSetsRead;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoHasEH;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoSkipPGOPT;
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;

// @ 0x10296100 exact
void sub_10296100()
{
    FPogoDataSetsRead.value = 0;
}

// @ 0x10296110 exact
void sub_10296110()
{
    FPogoHasEH.value = 0;
}

// @ 0x10296120 exact
void sub_10296120()
{
    FPogoSkipPGOPT.value = 0;
}

// @ 0x10296130 exact
void sub_10296130()
{
    PogoDataSetsFreeList.value = 0;
}

// @ 0x10296140 exact
void sub_10296140()
{
    // The 8-byte global is cleared with memset.
    memset(&g_103fa258, 0, 8);
}

// @ 0x10296150 exact
void sub_10296150()
{
    g_103fa260 = 0;
}

// @ 0x10296160 exact
void sub_10296160()
{
    PogoPrepNodeCount.value = 0;
}

// @ 0x10296170 exact
void sub_10296170()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&PogoPrepTotalDynInst.value)[0] = 0;
    ((volatile int *)&PogoPrepTotalDynInst.value)[1] = 0;
}

// @ 0x10296190 exact
void sub_10296190()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&PogoPrepTotalStaInst.value)[0] = 0;
    ((volatile int *)&PogoPrepTotalStaInst.value)[1] = 0;
}
