// Region-tree helpers (rgn.obj).
struct tagREGION { char pad[4]; int kind; char pad2[8]; tagREGION* parent; char rest[0x40]; };
enum REGIONKIND { RK_0, RK_1, RK_2, RK_3, RK_5 = 5 };
extern __declspec(thread) void* tls_11408;
class Tuple { public: char pad[0x10]; Tuple* next; };
extern __declspec(thread) Tuple* tls_113fc;

// @ 0x101e42a0 exact
tagREGION* __fastcall RgnFindContainingHandler(tagREGION* r)
{
    for (;;) {
        if (!r)
            break;
        if (r->kind != 3)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e4270 exact
tagREGION* __fastcall RgnFindContainingFunclet(tagREGION* r)
{
    for (;;) {
        if (!r)
            break;
        int k = r->kind;
        if (k == 5 || k == 6 || k == 7 || k == 8 || k == 2)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e42c0 exact
tagREGION* __fastcall RgnFindParentKind(tagREGION* r, REGIONKIND)
{
    for (;;) {
        if (!r)
            break;
        if (r->kind == 3)
            break;
        r = r->parent;
    }
    return r;
}

// @ 0x101e42e0 exact
int __fastcall RgnIs1DominatedBy2(tagREGION* a, tagREGION* b)
{
    if (!a || !b)
        return 0;
    do {
        if (a == b)
            return 1;
        a = a->parent;
        if (a == b)
            return 1;
    } while (a);
    return 0;
}

// @ 0x101e4500 exact
void __fastcall RgnMovTupsToParentRegion(tagREGION* r)
{
    *(unsigned*)((char*)r + 0x5c) &= ~2u;
    *(void**)((char*)r + 0x60) = tls_11408;
}

// @ 0x101e4520 exact
void __fastcall RgnPopFinally(Tuple*)
{
    Tuple* t = tls_113fc;
    tls_113fc = t->next;
    tls_113fc = tls_113fc->next;
}

struct RgnNode { char pad[4]; RgnNode* next; char pad2[4]; unsigned char op; unsigned char flags; };
struct RgnList { char pad[4]; RgnNode* head; };
struct tagBLOCK { char pad[0x1c]; RgnList* list; RgnNode* end; };
void __cdecl set_region(tagREGION*);

// @ 0x101e45b0 open regalloc: the original keeps the block in esi and the node in ecx
void __fastcall RgnSetRegionBlock(tagBLOCK* b, tagREGION* r)
{
    tagBLOCK* block = b;
    tagREGION* region = r;
    for (RgnNode* n = block->list->head; n != block->end; n = n->next) {
        if (!(n->flags & 1) && n->op == 0x1a)
            set_region(region);
    }
}

// @ 0x101e45e0 open regalloc: the original keeps the region at +0x20 in esi and reloads the flags from memory
void __fastcall RgnTranslateFinally(tagREGION* r)
{
    tagREGION* p = r->parent;
    *(void**)((char*)r + 0x24) = p;
    *(void**)((char*)p + 0x28) = r;
    tagREGION* s = *(tagREGION**)((char*)r + 0x20);
    unsigned* flags = (unsigned*)((char*)r + 0x30);
    unsigned d = (*(unsigned char*)((char*)s + 0x50) >> 3) & 1;
    *flags ^= ((*flags ^ d) & 1);
    unsigned v = *(unsigned*)((char*)s + 0x48) * 2;
    *flags ^= ((v ^ *flags) & 2);
}

tagREGION* __fastcall RgnMakeRegion(REGIONKIND, Tuple*, int, Tuple*);

// @ 0x101e41b0 open other: the original reads TLS through fs:[0x2c], this build through fs:[0]
void __fastcall RgnCreateAndPushFinally(int, Tuple* t)
{
    tagREGION* r = RgnMakeRegion(RK_5, tls_113fc, (int)t, t);
    tls_113fc = (Tuple*)r;
    *(void**)((char*)r + 0x20) = (void*)*(void**)((char*)t + 0x3c);
}
