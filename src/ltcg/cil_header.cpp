struct _iobuf;
struct tagCOFF_PHYSSECT {
    char field_0[0x1c];
    unsigned long field_1c;
};
template<int N, class T> class BTree {
public:
    T *Find(unsigned);
};
#pragma pack(push, 1)
struct CilSection {
    char field_0[0x18];
    unsigned long field_18;
    char field_1c[0x32];
    unsigned section;
};
#pragma pack(pop)
extern CilSection *g_103e7f90;
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;
void UtcCOMWriteCilObjHeader(_iobuf *, unsigned long, unsigned long, unsigned long, unsigned long);

// @ 0x101a95b0 open 90% regalloc: saves ebx and keeps size in esi rather than using ecx and a spare stack word
void LtcgWriteCilObjHeader(_iobuf *file, unsigned long first, unsigned long second)
{
    unsigned long offset, size;
    if (!g_103e7f90)
        offset = size = 0;
    else {
        size = g_103e6fe0->Find(g_103e7f90->section)->field_1c;
        offset = g_103e7f90->field_18;
    }
    UtcCOMWriteCilObjHeader(file, first, second, offset, size);
}
