// Closes the listing buffer for a function and spills pending listing buffers.
class LISTER_BUFFER {
public:
    void Close();
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0xb6];
    LISTER_BUFFER *listerBuf; // 0xb6
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *sym; // 0x00
};

struct LiSrc {
    char pad_00[0x10];
    int field_10;   // 0x10
};

void __fastcall LiSpillBuffers();
extern __declspec(thread) int tls_9890;
extern __declspec(thread) LiSrc *tls_9894;

// @ 0x10064570 forced 0,2,3,5,1,4; frame align pad
void __fastcall LiCloseFunc(tagFUNC *fn)
{
    if (tls_9894)
        tls_9894->field_10 = tls_9890;
    if (fn && fn->sym->listerBuf)
        fn->sym->listerBuf->Close();
    LiSpillBuffers();
}
