// One-word global initialisers from misc.obj: each stores one word to the
// global it names. The functions carry their addresses.
class ValidateNoWorkerWrite {};
struct tagSYMBOL;
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern volatile int g_103e80f0, g_103e80f4, g_103e80f8, g_103e80fc;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortHigh;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortLow;
extern AccessControlled<int, ValidateNoWorkerWrite> DbAV;
extern AccessControlled<int, ValidateNoWorkerWrite> DbDivByZero;
extern AccessControlled<int, ValidateNoWorkerWrite> DbStackO;
extern volatile int g_103e811c, g_103e8118, g_103e8104, g_103e8108;
extern volatile int g_103e80cc, g_103e8080, g_103e807c, g_103e815c;
extern volatile int g_103e8084, g_103e80b4, g_103e80a8, g_103e8154, g_103e80ac;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoCodeCoverage;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNoDllMainCallback;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNoShare;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNotOptEditedFunc;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOptDeadFunc;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoRelax;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoSafeMode;
extern volatile int g_103e8124, g_103e8120, g_103e8074, g_103e80c0, g_103e8070;
extern volatile int g_103e8008, g_103e8078, g_103e8158;
extern AccessControlled<int, ValidateNoWorkerWrite> InitialAppDomain;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILDebug;
extern volatile int g_103e812c, g_103e8128, g_103e80ec, g_103e80a4;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;
extern volatile int g_103e8164;
class rwlock;
extern rwlock *global_symtab_lock;
typedef rwlock *rwlock_ptr;
class InitSSEConstantNegDoubleMask256 {};
class InitSSEConstantNegFloatMask256 {};
class InitSSEConstantNegDoubleMask {};
class InitSSEConstantNegFloatMask {};
template <class T, rwlock_ptr &Lock, class Init> class SingletonPtr {
public:
    volatile T value;
};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask256> MscSSENegDoubleMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegDoubleMask> MscSSENegDoubleMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask256> MscSSENegFloatMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantNegFloatMask> MscSSENegFloatMask;
extern volatile int g_103e80b8, g_103e8088, g_103e80c4, g_103e8134, g_103e8100;
extern volatile int g_103e8148, g_103e80bc, g_103e80d8, g_103e80dc, g_103e809c;
extern volatile int g_103e80a0, g_103e8130, g_103e801c, g_103e8030;
class InitSSEConstantAbsDoubleMask256 {};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask256> SSEAbsDoubleMask256;
class InitSSEConstantAbsDoubleMask {};
class InitSSEConstantAbsFloatMask256 {};
class InitSSEConstantAbsFloatMask {};
class InitSSEConstantAllOnesMask256 {};
class InitSSEConstantAllOnesMask {};
class InitSSEConstantConvertUInt32Table {};
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsDoubleMask> SSEAbsDoubleMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask256> SSEAbsFloatMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAbsFloatMask> SSEAbsFloatMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask256> SSEAllOnesMask256;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantAllOnesMask> SSEAllOnesMask;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstantConvertUInt32Table> SSEConvertUInt32Table;
extern volatile int g_103e80d4, g_103e80d0, g_103e80c8, g_103e8190;
extern volatile int g_103e819c, g_103e8180, g_103e8174, g_103e8168, g_103e8194;
extern volatile int g_103e8178, g_103e8170, g_103e817c, g_103e816c, g_103e8198;
extern volatile int g_103e8184, g_103e8188, g_103e818c, g_103e808c, g_103e8098;
extern volatile int g_103e8090, g_103e8094, g_103e80e4, g_103e80e8, g_103e80e0;
extern volatile int g_103e8034, g_103e800c, g_103e8010, g_103e8014, g_103e8018;
extern volatile int g_103e80b0, g_103e814c, g_103e8150, g_103e8038, g_103e803c;
extern volatile int g_103e8044, g_103e8040;
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<__int64> totalNumberOfFunc;
extern InterlockedCounter<__int64> totalNumberOfMnFunc;

// @ 0x10284110 exact
void sub_10284110()
{
    g_103e80f0 = 0;
}

// @ 0x10284120 exact
void sub_10284120()
{
    g_103e80fc = 0;
}

// @ 0x10284130 exact
void sub_10284130()
{
    g_103e80f8 = 0;
}

// @ 0x10284140 exact
void sub_10284140()
{
    g_103e80f4 = 0;
}

// @ 0x10284150 exact
void sub_10284150()
{
    DataSortHigh.value = 0xffffffff;
}

// @ 0x10284160 exact
void sub_10284160()
{
    DataSortLow.value = 0;
}

// @ 0x10284170 exact
void sub_10284170()
{
    DbAV.value = 0;
}

// @ 0x10284180 exact
void sub_10284180()
{
    DbDivByZero.value = 0;
}

// @ 0x10284190 exact
void sub_10284190()
{
    g_103e811c = 0;
}

// @ 0x102841a0 exact
void sub_102841a0()
{
    g_103e8118 = 0;
}

// @ 0x102841b0 exact
void sub_102841b0()
{
    DbStackO.value = 0;
}

// @ 0x102841c0 exact
void sub_102841c0()
{
    g_103e8104 = 0;
}

// @ 0x102841d0 exact
void sub_102841d0()
{
    g_103e8108 = 0;
}

// @ 0x102841e0 exact
void sub_102841e0()
{
    g_103e80cc = 0;
}

// @ 0x102841f0 exact
void sub_102841f0()
{
    g_103e8080 = 0;
}

// @ 0x10284200 exact
void sub_10284200()
{
    g_103e807c = 0;
}

// @ 0x10284210 exact
void sub_10284210()
{
    g_103e815c = 0;
}

// @ 0x10284220 exact
void sub_10284220()
{
    g_103e8084 = 0;
}

// @ 0x10284230 exact
void sub_10284230()
{
    g_103e80b4 = 0;
}

// @ 0x10284240 exact
void sub_10284240()
{
    g_103e80a8 = 0;
}

// @ 0x10284250 exact
void sub_10284250()
{
    g_103e8154 = 0;
}

// @ 0x10284260 exact
void sub_10284260()
{
    g_103e80ac = 0;
}

// @ 0x10284270 exact
void sub_10284270()
{
    FPogoCodeCoverage.value = 0;
}

// @ 0x10284280 exact
void sub_10284280()
{
    FPogoDiagnose.value = 0;
}

// @ 0x10284290 exact
void sub_10284290()
{
    FPogoKmode.value = 0;
}

// @ 0x102842a0 exact
void sub_102842a0()
{
    FPogoNoDllMainCallback.value = 0;
}

// @ 0x102842b0 exact
void sub_102842b0()
{
    FPogoNoShare.value = 0;
}

// @ 0x102842c0 exact
void sub_102842c0()
{
    FPogoNotOptEditedFunc.value = 0;
}

// @ 0x102842d0 exact
void sub_102842d0()
{
    FPogoNtoskrnl.value = 0;
}

// @ 0x102842e0 exact
void sub_102842e0()
{
    FPogoOptDeadFunc.value = 0;
}

// @ 0x102842f0 exact
void sub_102842f0()
{
    FPogoRelax.value = 0;
}

// @ 0x10284300 exact
void sub_10284300()
{
    FPogoSafeMode.value = 0;
}

// @ 0x10284310 exact
void sub_10284310()
{
    g_103e8124 = 0;
}

// @ 0x10284320 exact
void sub_10284320()
{
    g_103e8120 = 0;
}

// @ 0x10284330 exact
void sub_10284330()
{
    g_103e8074 = 0;
}

// @ 0x10284340 exact
void sub_10284340()
{
    g_103e80c0 = 0;
}

// @ 0x10284350 exact
void sub_10284350()
{
    g_103e8070 = 0;
}

// @ 0x10284360 exact
void sub_10284360()
{
    g_103e8008 = 0;
}

// @ 0x10284370 exact
void sub_10284370()
{
    g_103e8078 = 0;
}

// @ 0x10284380 exact
void sub_10284380()
{
    g_103e8158 = 0;
}

// @ 0x10284390 exact
void sub_10284390()
{
    InitialAppDomain.value = 0;
}

// @ 0x102843a0 exact
void sub_102843a0()
{
    MSILDebug.value = 0;
}

// @ 0x102843b0 exact
void sub_102843b0()
{
    g_103e812c = 0;
}

// @ 0x102843c0 exact
void sub_102843c0()
{
    g_103e8128 = 0;
}

// @ 0x102843d0 exact
void sub_102843d0()
{
    g_103e80ec = 0;
}

// @ 0x102843e0 exact
void sub_102843e0()
{
    g_103e80a4 = 1;
}

// @ 0x102843f0 exact
void sub_102843f0()
{
    MscInitializerDummyFuncSymbol.value = 0;
}

// @ 0x10284400 exact
void sub_10284400()
{
    g_103e8164 = 0;
}

// @ 0x10284410 exact
void sub_10284410()
{
    MscSSENegDoubleMask256.value = 0;
}

// @ 0x10284420 exact
void sub_10284420()
{
    MscSSENegDoubleMask.value = 0;
}

// @ 0x10284430 exact
void sub_10284430()
{
    MscSSENegFloatMask256.value = 0;
}

// @ 0x10284440 exact
void sub_10284440()
{
    MscSSENegFloatMask.value = 0;
}

// @ 0x10284450 exact
void sub_10284450()
{
    g_103e80b8 = 1;
}

// @ 0x10284460 exact
void sub_10284460()
{
    g_103e8088 = 0;
}

// @ 0x10284470 exact
void sub_10284470()
{
    g_103e80c4 = 0;
}

// @ 0x10284480 exact
void sub_10284480()
{
    g_103e8134 = 0;
}

// @ 0x10284490 exact
void sub_10284490()
{
    g_103e8100 = 0;
}

// @ 0x102844a0 exact
void sub_102844a0()
{
    g_103e8148 = 0;
}

// @ 0x102844b0 exact
void sub_102844b0()
{
    g_103e80bc = 0;
}

// @ 0x102844c0 exact
void sub_102844c0()
{
    g_103e80d8 = 0;
}

// @ 0x102844d0 exact
void sub_102844d0()
{
    g_103e80dc = 0;
}

// @ 0x102844e0 exact
void sub_102844e0()
{
    g_103e809c = 0;
}

// @ 0x102844f0 exact
void sub_102844f0()
{
    g_103e80a0 = 0;
}

// @ 0x10284500 exact
void sub_10284500()
{
    g_103e8130 = 0;
}

// @ 0x10284510 exact
void sub_10284510()
{
    g_103e801c = 0;
}

// @ 0x10284520 exact
void sub_10284520()
{
    g_103e8030 = 0;
}

// @ 0x10284530 exact
void sub_10284530()
{
    SSEAbsDoubleMask256.value = 0;
}

// @ 0x10284540 exact
void sub_10284540()
{
    SSEAbsDoubleMask.value = 0;
}

// @ 0x10284550 exact
void sub_10284550()
{
    SSEAbsFloatMask256.value = 0;
}

// @ 0x10284560 exact
void sub_10284560()
{
    SSEAbsFloatMask.value = 0;
}

// @ 0x10284570 exact
void sub_10284570()
{
    SSEAllOnesMask256.value = 0;
}

// @ 0x10284580 exact
void sub_10284580()
{
    SSEAllOnesMask.value = 0;
}

// @ 0x10284590 exact
void sub_10284590()
{
    SSEConvertUInt32Table.value = 0;
}

// @ 0x102845a0 exact
void sub_102845a0()
{
    g_103e80d4 = 0;
}

// @ 0x102845b0 exact
void sub_102845b0()
{
    g_103e80d0 = 0;
}

// @ 0x102845c0 exact
void sub_102845c0()
{
    g_103e80c8 = 0;
}

// @ 0x102845d0 exact
void sub_102845d0()
{
    g_103e8190 = 0x9000;
}

// @ 0x102845e0 exact
void sub_102845e0()
{
    g_103e819c = 0x5008;
}

// @ 0x102845f0 exact
void sub_102845f0()
{
    g_103e8180 = 0;
}

// @ 0x10284600 exact
void sub_10284600()
{
    g_103e8174 = 0x1002;
}

// @ 0x10284610 exact
void sub_10284610()
{
    g_103e8168 = 0x1004;
}

// @ 0x10284620 exact
void sub_10284620()
{
    g_103e8194 = 0x1008;
}

// @ 0x10284630 exact
void sub_10284630()
{
    g_103e8178 = 0x1001;
}

// @ 0x10284640 exact
void sub_10284640()
{
    g_103e8170 = 0x3008;
}

// @ 0x10284650 exact
void sub_10284650()
{
    g_103e817c = 0x2001;
}

// @ 0x10284660 exact
void sub_10284660()
{
    g_103e816c = 0x8000;
}

// @ 0x10284670 exact
void sub_10284670()
{
    g_103e8198 = 0xe004;
}

// @ 0x10284680 exact
void sub_10284680()
{
    g_103e8184 = 0xc020;
}

// @ 0x10284690 exact
void sub_10284690()
{
    g_103e8188 = 0xd020;
}

// @ 0x102846a0 exact
void sub_102846a0()
{
    g_103e818c = 0xe020;
}

// @ 0x102846b0 exact
void sub_102846b0()
{
    g_103e808c = 0;
}

// @ 0x102846c0 exact
void sub_102846c0()
{
    g_103e8098 = 0;
}

// @ 0x102846d0 exact
void sub_102846d0()
{
    g_103e8090 = 0;
}

// @ 0x102846e0 exact
void sub_102846e0()
{
    g_103e8094 = 0;
}

// @ 0x102846f0 exact
void sub_102846f0()
{
    g_103e80e4 = 0;
}

// @ 0x10284700 exact
void sub_10284700()
{
    g_103e80e8 = 1;
}

// @ 0x10284710 exact
void sub_10284710()
{
    g_103e80e0 = 0;
}

// @ 0x10284720 exact
void sub_10284720()
{
    g_103e8034 = 0;
}

// @ 0x10284730 exact
void sub_10284730()
{
    g_103e800c = 0;
}

// @ 0x10284740 exact
void sub_10284740()
{
    g_103e8010 = 0;
}

// @ 0x10284750 exact
void sub_10284750()
{
    g_103e8014 = 0;
}

// @ 0x10284760 exact
void sub_10284760()
{
    g_103e8018 = 0;
}

// @ 0x10284770 exact
void sub_10284770()
{
    g_103e80b0 = 6;
}

// @ 0x10284780 exact
void sub_10284780()
{
    g_103e814c = 0;
}

// @ 0x10284790 exact
void sub_10284790()
{
    g_103e8150 = 0;
}

// @ 0x102847a0 exact
void sub_102847a0()
{
    g_103e8038 = 0;
}

// @ 0x102847b0 exact
void sub_102847b0()
{
    g_103e803c = 0;
}

// @ 0x102847c0 exact
void sub_102847c0()
{
    g_103e8044 = 0;
}

// @ 0x102847d0 exact
void sub_102847d0()
{
    g_103e8040 = 0;
}

// @ 0x102847e0 exact
void sub_102847e0()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&totalNumberOfFunc.value)[0] = 0;
    ((volatile int *)&totalNumberOfFunc.value)[1] = 0;
}

// @ 0x10284800 exact
void sub_10284800()
{
    // The __int64 counter is cleared one word at a time.
    ((volatile int *)&totalNumberOfMnFunc.value)[0] = 0;
    ((volatile int *)&totalNumberOfMnFunc.value)[1] = 0;
}
