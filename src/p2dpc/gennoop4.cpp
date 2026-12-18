struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE;
struct ptrInfo {
    int field_0, field_4;
    int pad[6];
    tagSYM *sym;   // 0x20
};
struct Table { int pad[0x38 / 4]; int field_38; };
struct CompileUnit { int pad[0x8c / 4]; Table *table; };
void *__fastcall sub_102342d0();
struct DPCCodeEmitter {
    int pad[0xd8 / 4];
    int field_d8;
protected:
    template <int N> int __thiscall GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    static int __fastcall GetSymHLSLSize(tagSYM *);
};

// @ 0x10227e10 open schedule: original keeps result in esi and uses sete/imul for the size test; this build uses different registers.
template <int N>
int __thiscall DPCCodeEmitter::GenNoOp(unsigned a, const ptrInfo &p, Tuple *t, unsigned b, BASE_TYPE_ID_TYPE c, unsigned d)
{
    CompileUnit *cu = (CompileUnit *)sub_102342d0();
    if (a == (unsigned)cu->table->field_38)
        return 1;
    int result = 0;
    if (b == 1) {
        if (a <= (unsigned)field_d8 && p.field_0 == 0 && p.field_4 == 0)
            return 1;
    }
    unsigned factor = ((int)c == 5) ? 5 : 4;
    if (GetSymHLSLSize(p.sym) >= (int)(factor * d))
        return result;
    return 1;
}

template int __thiscall DPCCodeEmitter::GenNoOp<5>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
