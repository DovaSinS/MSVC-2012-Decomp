// Machine-dependent initialisation and shutdown of the compiler's clean-up list.
#include "tuple.h"

struct tagSYMTAB;
struct tagSYMBOL;
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };

tagSYMBOL *__fastcall newnametabwithname(char *, tagSYMTAB *, unsigned, __int64,
                                         unsigned short, tagMEMPOOL, int,
                                         unsigned long, unsigned char, int);
extern char Symtab0[];
extern char g_10016774[];
extern int g_103fa808;
extern int ImageBaseSsr;

struct MdmTlsState {
    char pad_0[0x11968];
    void *cleanupList;              // 0x11968
};
extern __declspec(thread) MdmTlsState tls_0;

void __fastcall MdmEndClean();

void __fastcall MdmInitClean();

// @ 0x1019ce10 open frame: the original builds an 8-byte-aligned ebp frame; the build has none and hoists xor eax,eax above the prologue
void __fastcall MdmCreateImageBase()
{
    ImageBaseSsr = (int)newnametabwithname(g_10016774, (tagSYMTAB *)Symtab0,
                                           7, (__int64)0x200000000, 4,
                                           (tagMEMPOOL)2, 0, 0, 1, 0);
}
