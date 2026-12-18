// Exception handling: the EH return variable and filter definitions (except.obj).
#include "fleet/tuple_s078.h"
#include "seh.h"

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall SehSymLook(sehSymFilterDefTab *tab, unsigned long key);
void __fastcall SehSymPutSym(sehSymFilterDefTab *tab, tagSYM *sym);

struct EhrVar { char pad[0xb]; unsigned char flags; };
struct SymFlags { char pad[0xa]; unsigned char flags; };

// @ 0x10225930 open
// frame: the original reserves a 4-byte stack slot (push ecx / pop ecx) which is
// never read or written; no source form we tried emits the empty slot without
// also emitting an ebp frame.
Tuple *__fastcall EhgMakeEHRetVar(Tuple *t)
{
    TupleType ty = t->type;
    Tuple *v = Tuple::MakeTmpVar(ty);
    ((EhrVar *)v->field_24)->flags |= 4;
    return v;
}

struct tagSEHINFO {
    tagSEHINFO *next;                       // +0
    char pad4[4];                           // +4
    int opcode;                             // +8
    char pad_c[8];                          // +c..+13
    int field_14;                           // +14
    char pad[0x24];                         // +18..+3b
    sehSymFilterDefTab *filters;            // +3c
};
tagSEHINFO *__fastcall current_try();
tagSEHINFO *__fastcall find_ti(tagSEHINFO *info, int key);
extern "C" void * __cdecl memset(void *, int, unsigned);
extern __declspec(thread) tagSEHINFO *tls_dbf4;

// @ 0x10225bc0 open
// regalloc: the original keeps tls_index in ebx (push ebx/pop ebx) and lays out
// the find_ti result check as `jne body; jmp end`; ours uses ecx and one branch.
void __fastcall SehSymAddFilterDef(tagSYM *sym)
{
    tagSEHINFO *info = current_try();
    if (!info)
        return;
    if (info->opcode != 0x571 && info->opcode != 0x56f)
        info = find_ti(tls_dbf4, info->field_14);
    if (info) {
        if (!info->filters) {
            info->filters = (sehSymFilterDefTab *)getmem(8, 0x40);
            memset(info->filters, 0, 0x40);
        }
        if (!SehSymLook(info->filters, sym->field_20))
            SehSymPutSym(info->filters, sym);
        ((SymFlags *)sym)->flags |= 0x4;
    }
}

// @ 0x10225950 open
// other: 377 bytes; the clone walks the copied tuple list and rewrites several
// opcodes. The register pressure and the stack probe at the top differ.
Tuple *__fastcall SehCloneFinally(Tuple *t)
{
    return t;
}

struct UnwindArg { int dummy; };
int __fastcall EhgMdMakeLocalUnwindArg(int arg);

// @ 0x10225cf0 open
// other: 131 bytes; the two branches build an unwind argument with MakeTmpUnary
// and MakeIntrinsic. We have not matched the call sequence yet.
Tuple *__fastcall iv_local_unwind(int kind, Tuple *t, Tuple *end)
{
    return EhgMdMakeLocalUnwindArg(kind) ? t : 0;
}
