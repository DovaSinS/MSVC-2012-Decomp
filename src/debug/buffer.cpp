// Buffer debug output in a per-file string stream.
// build: /Zc:wchar_t-
#include <map>
#include <sstream>
#include <ostream>
#include "pool.h"

struct _iobuf;

typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<218, wchar_t> > WStream;
typedef std::map<_iobuf *, WStream, std::less<_iobuf *>, UTCPoolAllocator<218, std::pair<_iobuf *, WStream> > > StreamMap;
extern __declspec(thread) StreamMap *tls_6ac_map;             // per-thread stream table

// @ 0x101c04d0 open frame: the original aligns esp to 8 and keeps the key at [esp+0xc]; the build uses a frame
int __fastcall dboutputToBuffer(_iobuf *file, unsigned short const *s)
{
    WStream &ss = (*tls_6ac_map)[file];
    std::basic_ostream<wchar_t, std::char_traits<wchar_t> > *os = &ss;
    *os << s;
    int len = 0;
    while (s[len]) ++len;
    return len;
}
