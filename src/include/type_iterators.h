#pragma once

// Iterator comparisons are out of line in the linked type-system walks.
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct _Simple_types { typedef T value_type; };
template<class Traits> class _Vector_val : public Traits {};
template<class V> class _Vector_const_iterator {
public:
    typename V::value_type *ptr;
    bool operator==(const _Vector_const_iterator &) const;
    bool operator!=(const _Vector_const_iterator &) const;
};
template<class T, class A> class vector {
public:
    T *first, *last, *limit;
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
};
}
