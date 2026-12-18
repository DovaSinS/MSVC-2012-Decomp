// Building this file with /GL lets the compiler see that _Buyheadnode never reads its `this` argument, as it did in
// the original whole-program build, so the call needs no ecx setup.
// build: ltcg
struct tagBV;
class IndirMap {
public:
    void *head;
    int field_4;
};

char *__fastcall getmem(unsigned int pool, unsigned int size);

namespace std {
template<class A, class B> struct pair {};
template<int N, class T> class UTCPoolAllocator {};
template<class T, class A> struct _Tree_base_types { typedef T value_type; };
template<class T, class P> struct _Tree_node { void *f0; void *f4; void *f8; };
template<int N, class T> struct _Tree_alloc {
    _Tree_node<typename T::value_type, void *> *_Buyheadnode();
};
}

typedef std::_Tree_alloc<0, std::_Tree_base_types<
    std::pair<const unsigned, tagBV *>,
    std::UTCPoolAllocator<13, std::pair<unsigned, tagBV *> > > > BVTreeAlloc;

template <int Pool, class T> T *__fastcall Allocate();

// @ 0x100cea80 open layout: with the real _Buyheadnode name and ltcg the body matches; the original moves the null return into a cold block with a redundant xor esi,esi, which cl 17 omits.
template <> IndirMap *__fastcall Allocate<13, IndirMap>()
{
    IndirMap *p = (IndirMap *)getmem(13, sizeof(IndirMap));
    if (!p)
        return 0;
    p->head = 0;
    p->field_4 = 0;
    p->head = ((BVTreeAlloc *)p)->_Buyheadnode();
    return p;
}
