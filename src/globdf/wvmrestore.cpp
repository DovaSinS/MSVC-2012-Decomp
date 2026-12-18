// globdf.obj: restoring whole-program value-number state from a function summary.

extern __declspec(thread) unsigned char tls_0[0x13000];

struct SdsuEntry {
    void *field_0;                // 0
    SdsuEntry *next;              // 4
    unsigned char field_8;        // 8
    char pad_9[0x53];             // 9..0x5b
    void *field_5c;               // 0x5c
    unsigned short field_60;      // 0x60
    char pad_62[2];
    void *field_64;               // 0x64
};

struct SdsuList {
    void *field_0;                // 0
    SdsuEntry *field_10;          // 0x10
};

struct Tuple {
    void *vtable;                 // 0
    Tuple *next;                  // 4
    int opcode;                   // 8
    char pad_c[1];
    unsigned char flags;          // 0xd
    char pad_e[0x3a];
    void *field_48;               // 0x48
    void *field_34;               // 0x34
};

struct IntrinInfo {
    void *field_0;                // 0
    IntrinInfo *next;             // 4
    Tuple *field_24;              // 0x24
    void *field_5c;               // 0x5c
    unsigned short field_60;      // 0x60
};

void __fastcall MscCanCSEIntrin(int id);
int __fastcall MscWantToCSEIntrin(Tuple *t);
int __fastcall SduTreeQuerySideEffect(Tuple *t);
int __fastcall CmpInstrs(void *a, void *b);
void __fastcall sub_101c2c80(void *a, void *b);

extern void *Intrin_attrs;

struct tagFUNC {
    char pad_0[8];
    SdsuList *field_8;            // 8
};

// @ 0x1009b9d0 open other: the original's cold blocks (cleared SDSU flags and the tuple-wide CSE scan) are placed far away; this body performs the same flag clearing, intrinsic CSE marking and final helper call
void GdfWvmRestoreSdsu(tagFUNC *func)
{
    if (!*(void **)&tls_0[0x123f4])
        return;

    SdsuList *sdsu = *(SdsuList **)&tls_0[0x11534];
    for (SdsuEntry *e = sdsu->field_10; e; e = e->next) {
        if (e->field_8 == 0x10)
            continue;
        e->field_5c = 0;
        e->field_60 &= (unsigned short)0xfffc;
        if ((char *)e + 0x64 >= *(char **)((char *)e + 4)) {
            for (void *p = e->field_0; p; p = *(void **)p)
                ;
        }
    }

    Tuple *t = *(Tuple **)((char *)*(void **)((char *)func->field_8) + 0x1c);
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x553) {
            int id = *(unsigned short *)((char *)t + 0x48);
            if (!(*(unsigned *)((char *)Intrin_attrs + id * 0x18) & 0x40)) {
                MscCanCSEIntrin(id);
                if (MscWantToCSEIntrin(t) && (unsigned)(id - 0xba5) <= 2) {
                    Tuple *src = *(Tuple **)((char *)t + 0x34);
                    IntrinInfo *info = *(IntrinInfo **)((char *)src + 0x24);
                    unsigned char shift = *(unsigned char *)((char *)src + 0xc);
                    if (((1u << shift) & 6)) {
                        if (!*(void **)((char *)info + 0x18) && !(*(unsigned short *)((char *)info + 0x60) & 2)
                            && !SduTreeQuerySideEffect(t)) {
                            if (!info->field_5c)
                                info->field_5c = t;
                            else if (CmpInstrs(info->field_5c, t))
                                info->field_60 |= 2;
                        }
                    }
                }
            }
        }
        for (Tuple *u = *(Tuple **)((char *)t + 0x34); u; u = *(Tuple **)((char *)u + 4)) {
            IntrinInfo *info = *(IntrinInfo **)((char *)u + 0x24);
            if (((1u << *(unsigned char *)((char *)u + 0xc)) & 6))
                continue;
            if (!*(void **)((char *)info + 0x18))
                continue;
            *(unsigned short *)((char *)info + 0x60) |= 2;
        }
    }
    sub_101c2c80(*(void **)((char *)func->field_8 + 4), *(void **)*(void **)((char *)func->field_8));
}
