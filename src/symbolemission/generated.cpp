#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    void *module;
    char field_c[0x2f];
    unsigned flags_3b;
};
#pragma pack(pop)
extern void *g_103f33b4;                           // SymbolEmission::CompilerGeneratedModule
class SymbolEmission {
public:
    static void MarkAsCompilerGenerated(tagSYMBOL *sym);
};

// Marks a symbol as made by the compiler and moves it to the module kept for those.
// @ 0x101a9d80 exact
void SymbolEmission::MarkAsCompilerGenerated(tagSYMBOL *sym)
{
    sym->module = g_103f33b4;
    sym->flags_3b |= 0x2000;
}
