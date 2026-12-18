// Immediate-value hash table of the global-register pass.

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

struct tagSYM;
struct tagIMMEDHASH {
    tagIMMEDHASH *next;                             // 0x0
    tagSYM *sym;                                    // 0x4
    char pad_8[0x20];                               // 0x8
};
struct TlsState {
    char pad_0[0xdfa0];                             // 0x0
    tagIMMEDHASH *buckets[1];                       // 0xdfa0
};

char *__fastcall getmem(unsigned pool, unsigned size);

__forceinline TlsState *getTls(unsigned int idx)
{
    TlsState **table = (TlsState **)__readfsdword(0x2c);
    return table[idx];
}

// @ 0x10188e10 open regalloc: the body and TLS access match byte for byte except that the build puts the fs base in edi and the thread index in esi where the original does the reverse (mov edi,[tls_index] / mov esi,fs:[0x2c]); explicit __readfsdword, __declspec(thread), reordered loads, a forceinline helper taking the index and a volatile slot all chose the same registers
tagIMMEDHASH *__fastcall GrgAddToImmedHashTable(tagSYM *sym, unsigned int index)
{
    tagIMMEDHASH *node = (tagIMMEDHASH *)getmem(8, 0x28);
    TlsState *tls = getTls(tls_index);
    node->next = tls->buckets[index];
    tls->buckets[index] = node;
    node->sym = sym;
    return node;
}

struct HashSym {
    char pad_0[0x20];
    unsigned int field_20;                          // 0x20
    char pad_24[8];
    HashSym *field_2c;                              // 0x2c
    char pad_30[4];
    unsigned char byte_34;                          // 0x34
    char pad_35[6];
    unsigned short bits_3b;                         // 0x3b
    char pad_3d[0x23];
    unsigned short word_60;                         // 0x60
};
class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    char pad_d[0x17];
    HashSym *sym;                                   // 0x24
    unsigned int field_28;                          // 0x28
};
extern unsigned int g_20;

// @ 0x10188db0 open other: the original starts with a kind-1 sym->field_2c chain before its frame, tests an unaligned dword at sym+0x3b and reads a word at sym+0x60; this build puts the chain inside the loop, aligns that field to 0x3c and lands the word at 0x62, so the branch layout and several offsets differ
unsigned __fastcall GrgImmedTupleHash(Tuple *t, tagSYM *)
{
    Tuple *u = t;
    if (!u)
        return 0;
    unsigned int v;
    for (;;) {
        unsigned char kind = u->kind;
        if (kind == 1) {
            HashSym *s = u->sym;
            if (s->field_2c) {
                u = (Tuple *)s->field_2c;
                continue;
            }
            v = 0;
            break;
        }
        if (kind == 7) {
            v = u->field_28;
            break;
        }
        HashSym *s = u->sym;
        if (kind == 3) {
            v = s->field_20;
            break;
        }
        if (s->byte_34 == 4 && (s->bits_3b & 0x8000)) {
            v = s->word_60;
            break;
        }
        v = g_20;
        break;
    }
    return v & 0x3f;
}
