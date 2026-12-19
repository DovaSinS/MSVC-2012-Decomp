#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags_36;
    tagSYMBOL *next;
};
#pragma pack(pop)
extern tagSYMBOL *g_103e72bc;
extern void (*g_103e72f0)(tagSYMBOL *);
class SymbolEmission {
    static void EmitGlobalSegments();
};

// Writes out every global segment that was used.
// @ 0x100f5380 forced 0,4,1,3,5,2
void SymbolEmission::EmitGlobalSegments()
{
    for (tagSYMBOL *s = g_103e72bc; s; s = s->next)
        if (s->flags_36 & 1)
            g_103e72f0(s);
}
