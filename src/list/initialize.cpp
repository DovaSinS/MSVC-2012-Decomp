#include <stdio.h>
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
struct tagListFuncTable;
extern const tagListFuncTable LiMdWvmFuncTable, LiMdNativeFuncTable;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) const tagListFuncTable *tls_98a4;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<const char *, ValidateNoWorkerWrite> TextName, DataName, ConstName, BssName;

// @ 0x100f8630 forced 0,1,3,4,2
void LiInit()
{
    if (tls_850 && (tls_850->flags & 2)) {
        tls_98a4 = &LiMdWvmFuncTable;
        TextName.value = ".text";
        DataName.value = ".data";
        ConstName.value = ".rdata";
        BssName.value = ".bss";
    } else {
        tls_98a4 = &LiMdNativeFuncTable;
    }
}

struct ListingFile {
    char field_0[8];
    FILE *stream;
    char field_c[8];
    bool owned;
};
extern __declspec(thread) ListingFile *tls_6b8[10];
extern __declspec(thread) int tls_6e0;

// @ 0x101ab3b0 forced 0,6,1/2,3,4,5
void LiThreadEnd()
{
    for (int i = 0; i < tls_6e0; ++i) {
        ListingFile *file = tls_6b8[i];
        if (file->owned)
            fclose(file->stream);
    }
}
