// Creating a COMDAT virtual section (coffemit.obj).
struct tagCOFF_VIRTSECT {
    char field_0[4];
    void* field_4;
    char* field_8;
    char pad_c[4];
    void* field_10;
    unsigned short flags_14;
    unsigned char byte_16;
    char pad_17;
    long field_18;
    unsigned field_1c;
};

// The real member is BTree<tagCOFF_VIRTSECT*>::Append at 0x101a3760. Naming it
// after that address keeps this call resolvable without depending on how this
// compiler spells a pointer template argument in a mangled name.
template<class T> struct BTree { char pad[0x20]; unsigned count; unsigned sub_101a3760(T); };
extern void* (__fastcall* g_103e6fb4)(unsigned);
extern BTree<tagCOFF_VIRTSECT*>* g_103e6fdc;

// @ 0x101b6570 exact
long __fastcall CoffCreateComdatSection(char* name, unsigned long a, unsigned char b, long c, int)
{
    tagCOFF_VIRTSECT* s = (tagCOFF_VIRTSECT*)g_103e6fb4(0x20);
    s->flags_14 |= 8;
    s->field_1c = 0;
    s->field_8 = (char*)a;
    s->byte_16 = (unsigned char)b;
    s->field_18 = c;
    s->field_4 = name;
    unsigned r = g_103e6fdc->sub_101a3760(s);
    s->field_10 = (void*)r;
    return (long)r;
}
