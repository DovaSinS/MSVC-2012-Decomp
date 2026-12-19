// One-word global initialisers from pogo.obj. The first two globals have
// no public names, so they carry their addresses.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern volatile int g_103fa1ec, g_103fa1e8;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletelyAlreadyWarned;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoFilename;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoHotRegionThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoLogFilename;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoSpeedThreshold;
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<int> PogoStaInstLiveCount;
extern int g_103fa1f0, g_103fa1f4, g_103fa1f8, g_103fa1fc;

// @ 0x10295e60 exact
void sub_10295e60()
{
    g_103fa1ec = 0;
}

// @ 0x10295e70 exact
void sub_10295e70()
{
    g_103fa1e8 = 0;
}

// @ 0x10295e80 exact
void sub_10295e80()
{
    FPogoOverride.value = 0;
}

// @ 0x10295e90 exact
void sub_10295e90()
{
    PogoDisableCompletely.value = 0;
}

// @ 0x10295ea0 exact
void sub_10295ea0()
{
    PogoDisableCompletelyAlreadyWarned.value = 0;
}

// @ 0x10295eb0 exact
void sub_10295eb0()
{
    PogoFilename.value = 0;
}

// @ 0x10295ec0 exact
void sub_10295ec0()
{
    PogoHotRegionThreshold.value = 0x63;
}

// @ 0x10295ed0 exact
void sub_10295ed0()
{
    PogoIncrementalAllowed.value = 0;
}

// @ 0x10295ee0 exact
void sub_10295ee0()
{
    PogoInlineSpeedSizeRatio.value = 5;
}

// @ 0x10295ef0 exact
void sub_10295ef0()
{
    PogoInlineThreshold.value = 0x32;
}

// @ 0x10295f00 exact
void sub_10295f00()
{
    PogoLogFile.value = 0;
}

// @ 0x10295f10 exact
void sub_10295f10()
{
    PogoLogFilename.value = 0;
}

// @ 0x10295f20 exact
void sub_10295f20()
{
    PogoMasterFlag.value = 0;
}

// @ 0x10295f30 exact
void sub_10295f30()
{
    PogoNoMDSThunks.value = 0;
}

// @ 0x10295f40 exact
void sub_10295f40()
{
    PogoSpeedThreshold.value = 0x32;
}

// @ 0x10295f50 exact
void sub_10295f50()
{
    PogoStaInstLiveCount.value = 0;
}

// @ 0x10295f60 exact
void sub_10295f60()
{
    g_103fa1f0 = 0x1004;
}

// @ 0x10295f70 exact
void sub_10295f70()
{
    g_103fa1f4 = 0x1008;
}

// @ 0x10295f80 exact
void sub_10295f80()
{
    g_103fa1f8 = 0x2004;
}

// @ 0x10295f90 exact
void sub_10295f90()
{
    g_103fa1fc = 0x8000;
}
