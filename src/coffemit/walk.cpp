// build: ltcg /Ob1
#include "coffemit.h"

struct tagSTRINGTABLEITEM;
void SectionWrite(tagCOFF_PHYSSECT *);
void StringWrite(tagSTRINGTABLEITEM *);
void CoffDeleteSection(tagCOFF_VIRTSECT *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;

// Each specialization has one callback in the linked image.
static __forceinline void Visit(tagCOFF_PHYSSECT *item) { SectionWrite(item); }
static __forceinline void Visit(tagSTRINGTABLEITEM *item) { StringWrite(item); }
static __forceinline void Visit(tagCOFF_VIRTSECT *item) { CoffDeleteSection(item); }

template<int Pool, class T>
void BTree<Pool, T>::Walk(void (*)(T *))
{
    Foreach(true);
    while (T *item = Foreach(false))
        Visit(item);
}

// @ 0x100f6a50 open frame: missing the stack word before saving esi; the loop test follows SectionWrite
template void BTree<10, tagCOFF_PHYSSECT>::Walk(void (*)(tagCOFF_PHYSSECT *));
// @ 0x100f6cd0 open frame: missing the stack word before saving esi; the loop test follows StringWrite
template void BTree<10, tagSTRINGTABLEITEM>::Walk(void (*)(tagSTRINGTABLEITEM *));
// @ 0x100f5e00 open frame: missing the stack word before saving esi; the loop test follows CoffDeleteSection
template void BTree<10, tagCOFF_VIRTSECT>::Walk(void (*)(tagCOFF_VIRTSECT *));

// @ 0x100f8380 open frame: LTCG drops the callback value but omits the stack word and merges the returns
void CoffDeleteSections()
{
    typedef BTree<10, tagCOFF_VIRTSECT> Sections;
    // Load once so LTCG passes the tree in ecx instead of reloading it inside Walk.
    Sections *sections = (Sections *volatile &)g_103e6fdc;
    if (sections && P2IsCOM.value)
        sections->Walk(CoffDeleteSection);
}

extern int g_103e6fd8; // number of open sections

// @ 0x100f61e0 open frame: the build omits the stack word and moves the Foreach test to the loop tail
void CoffCloseAllSections()
{
    g_103e6fdc->Foreach(true);
    while (tagCOFF_VIRTSECT *section = g_103e6fdc->Foreach(false)) {
        if (section->flags_14 & 2) {
            section->flags_14 &= ~2;
            --g_103e6fd8;
        }
    }
}
