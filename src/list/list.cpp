// The assembly lister (list.obj).
#include "fleet/list_s050.h"

// Force the library string's constructor and _Tidy out of line, as they are in
// the original (built as a separate translation unit).
template <> __declspec(noinline) std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::basic_string() {}
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Tidy(bool, unsigned int) {}

// @ 0x101ce240 exact
LISTER_BUFFER::LISTER_BUFFER(tagSYMBOL *s) : symbol(s) {}

// @ 0x101ce3b0 exact
bool LISTER_BUFFER::ListBufferSorter::operator()(LISTER_BUFFER *a, LISTER_BUFFER *b) const
{
    tagSYMBOL *sb = b->symbol;
    tagSYMBOL *sa = a->symbol;
    return SymbolEmission::call(sa, sb) > 0;
}

// Referencing the comparator keeps it in the object with function-level linking.
static bool ListBufferSorter_use(LISTER_BUFFER *a, LISTER_BUFFER *b)
{
    LISTER_BUFFER::ListBufferSorter s;
    return s(a, b);
}
