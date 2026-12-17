struct tagSYM { int pad[4]; int field_c; int pad2; unsigned char type; int pad3[0x3c / 4]; int field_50; };
extern __declspec(thread) int *tls_11534;
int __fastcall sub_102348a0(tagSYM *);
bool __fastcall IsDPDebugInfoGenerationEnabled();
void __fastcall AddGroupSharedVarMapping(int, tagSYM *, int);

struct DPCCodeEmitter {
    void *vtable;
    char pad[0xfc];
    void *field_100;
protected:
    void __thiscall GenDeclFromBaseSym(tagSYM *);
    void __thiscall GenGroupVarsDecl();
};

// @ 0x102303e0 open regalloc: original keeps this in ebx and walks a TLS list; this build uses different registers.
void __thiscall DPCCodeEmitter::GenGroupVarsDecl()
{
    struct Node { Node *next; int count; int pad; tagSYM *items; };
    Node *list = (Node *)*(int *)((char *)*(int *)tls_11534 + 0x10);
    for (Node *n = list; n; n = n->next) {
        for (tagSYM *s = (tagSYM *)((char *)n->items + 0xc); (char *)s < (char *)n->items + n->count; s = (tagSYM *)((char *)s + 0x64)) {
            if (s->type == 0x10 || s == (tagSYM *)s->field_c || !sub_102348a0(s))
                continue;
            ((void (__thiscall *)(DPCCodeEmitter *))(*(void ***)this)[1])(this);
            GenDeclFromBaseSym(s);
            if (IsDPDebugInfoGenerationEnabled())
                AddGroupSharedVarMapping(*(int *)field_100, s, *(int *)((char *)s + 8));
        }
    }
}
