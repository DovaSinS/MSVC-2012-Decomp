struct tagSYM;
class Tuple;
enum BASE_TYPE_ID_TYPE;

struct ptrInfo {
    int field_0;
    int field_4;
    int pad[6];
    tagSYM *sym;   // 0x20
};

struct Table {
    int pad[0x38 / 4];
    int field_38;
};
struct CompileUnit {
    int pad[0x8c / 4];
    Table *table;   // 0x8c
};

void *__fastcall sub_102342d0();

struct DPCCodeEmitter {
    int pad[0xd8 / 4];
    int field_d8;
protected:
    template <int N> int __thiscall GenNoOp(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    static int __fastcall GetSymHLSLSize(tagSYM *);
    static int __fastcall GetMathOpPtrToSize(Tuple *);
};

// @ 0x10227d20 open regalloc: zero constant kept in edi and block order differ; offsets and logic match.
template <int N>
int __thiscall DPCCodeEmitter::GenNoOp(unsigned a, const ptrInfo &p, Tuple *t, unsigned b, BASE_TYPE_ID_TYPE c, unsigned d)
{
    int zero = 0;
    CompileUnit *cu = (CompileUnit *)sub_102342d0();
    if (a == cu->table->field_38)
        return 1;
    if (a > (unsigned)field_d8) {
        int s = GetSymHLSLSize(p.sym);
        int m = GetMathOpPtrToSize(t);
        return s < m ? 1 : 0;
    }
    if (p.field_0 == zero || p.field_4 == zero)
        return 1;
    return 0;
}

template int __thiscall DPCCodeEmitter::GenNoOp<3>(unsigned, const ptrInfo &, Tuple *, unsigned, BASE_TYPE_ID_TYPE, unsigned);
