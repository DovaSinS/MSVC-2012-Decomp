namespace TypeSystem {
struct OriginalTR {
    int field_0;
    int field_4;
};
}
inline void *operator new(unsigned, void *p)
{
    return p;
}
template <class T> class UTCPoolAllocatorBase {
public:
    void construct(T *const p, const T &value) const;
};

// Copies a type record into storage the pool handed out.
template <class T> void UTCPoolAllocatorBase<T>::construct(T *const p, const T &value) const
{
    new (p) T(value);
}

// @ 0x100f2e10 exact
template class UTCPoolAllocatorBase<TypeSystem::OriginalTR>;
