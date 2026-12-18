// The compiler's type-system interface.
#include "fleet/tuple_s084.h"

struct tagBV;
struct tagRICHTYPE {
    char *field_0;
    unsigned field_4;
};
struct _iobuf;
struct ValidateNoWorkerWrite {};
extern char g_1002ab9c[];

extern int fTypesAreClosedByDefault;
extern tagBV *closenessExceptions;
extern unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};

namespace std {
template <class T> struct _Simple_types { typedef T value_type; };
template <class Tr> class _Vector_val : public Tr {
public:
    typename Tr::value_type *_Myfirst, *_Mylast, *_Myend;
};
template <class Myval> class _Vector_const_iterator {
    typename Myval::value_type *_Myptr;
public:
    bool operator!=(const _Vector_const_iterator &) const;   // external, as in the original
    __forceinline typename Myval::value_type operator*() const { return *_Myptr; }
    __forceinline _Vector_const_iterator &operator++() { ++_Myptr; return *this; }
};
template <class T, class A> class vector {
    T *_Myfirst, *_Mylast, *_Myend;
public:
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    __forceinline const_iterator begin() const { const_iterator it; *(T **)&it = _Myfirst; return it; }
    __forceinline const_iterator end() const { const_iterator it; *(T **)&it = _Mylast; return it; }
};
}

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0xcc, tagRICHTYPE *> > TypeTable;

template <class T, class V> class AccessControlled {
    T ptr;
public:
    T operator->() const { return ptr; }
};

namespace TypeSystem {
    extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
    unsigned char __fastcall AnnotateIfTypeIsKnownOpen(unsigned);
    void __fastcall DumpNamesOfAggregateTypes(struct _iobuf *);
    tagRICHTYPE *__fastcall GetTypeWithVftables(const char *);
}
char *__fastcall GetTypeName(tagRICHTYPE *);
int fprintf(struct _iobuf *, const char *, ...);

// @ 0x101e70f0 open regalloc: the original saves ecx across the call and does not tail-call; the build tail-calls
unsigned char __fastcall TypeSystem::AnnotateIfTypeIsKnownOpen(unsigned id)
{
    if (!fTypesAreClosedByDefault)
        return 0;
    return SbvTestAndSetBit(closenessExceptions, id);
}

// @ 0x101e7110 open regalloc: the original keeps typeTable in edi and file in ebx; the build uses eax/edi
void __fastcall TypeSystem::DumpNamesOfAggregateTypes(struct _iobuf *file)
{
    TypeTable *table = typeTable.operator->();
    TypeTable::const_iterator it = table->begin(), end = table->end();
    for (; it != end; ++it) {
        tagRICHTYPE *t = *it;
        unsigned kind = t->field_4 & 0xff;
        if (kind == 3 || kind != 4)
            continue;
        fprintf(file, g_1002ab9c, t->field_0, GetTypeName(t));
    }
}

// @ 0x101e7180 open regalloc: same iterator shape as DumpNames; name comparison still differs
tagRICHTYPE *__fastcall TypeSystem::GetTypeWithVftables(const char *name)
{
    TypeTable *table = typeTable.operator->();
    TypeTable::const_iterator it = table->begin(), end = table->end();
    for (; it != end; ++it) {
        tagRICHTYPE *t = *it;
        unsigned kind = t->field_4 & 0xff;
        if (kind == 3)
            return t;
        if (kind != 4 || *(unsigned *)((char *)t + 0x20) == 0)
            continue;
        const char *tn = GetTypeName(t);
        const char *a = name, *b = tn;
        while (*a && *a == *b) { ++a; ++b; }
        if (*a == *b)
            return t;
    }
    return 0;
}
