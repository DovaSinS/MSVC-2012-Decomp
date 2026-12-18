namespace objf {
class Section {
public:
    virtual ~Section();
    int refs;
};
}
template <class T> class RefPtr {
    T *p;
    void Release();
};

// Drops a reference; the last one deletes the section.
template <class T> void RefPtr<T>::Release()
{
    if (p && --p->refs == 0)
        delete p;
}

// @ 0x100fdab0 exact
template class RefPtr<objf::Section>;
