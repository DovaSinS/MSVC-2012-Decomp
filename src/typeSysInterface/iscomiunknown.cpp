extern "C" __declspec(dllimport) int __cdecl strncmp(const char *a, const char *b, unsigned n);
extern const char g_1001944c[];
struct tagRICHTYPE;
namespace TypeSystem {
char *GetTypeName(tagRICHTYPE *type);

// 1 when the type's name starts like IUnknown's.
// @ 0x10134b10 open layout: the plain build drops an xor eax, eax where one block falls into the next; byte-exact with the block order 0,1,3,2,4 forced
int IsCOMIUnknown(tagRICHTYPE *type)
{
    char *name = GetTypeName(type);
    if (name && !strncmp(name, g_1001944c, 14))
        return 1;
    return 0;
}
}
