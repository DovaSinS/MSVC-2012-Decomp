// Writing the COFF fake comment (coffemit.obj).
struct tagIFILE;
struct tagSYMBOL;
extern __declspec(thread) tagIFILE* tls_58ec;
extern tagIFILE* g_103e6fc8;
tagIFILE* __fastcall IfileCreate(int, int, tagSYMBOL*);
void __fastcall IfilePutNbytes(const char*, unsigned, int);

// @ 0x101b66b0 open regalloc: the compiler takes the length base from esi, the original from edx
void __fastcall CoffObjComment(char* comment)
{
    tagIFILE* f = g_103e6fc8;
    if (!f) {
        f = IfileCreate((int)comment, 0, 0);
        g_103e6fc8 = f;
    }
    tls_58ec = f;
    char* p = comment;
    char* q = p + 1;
    char c;
    do {
        c = *p++;
    } while (c);
    IfilePutNbytes(comment, (unsigned)(p - q + 1), 0);
}
