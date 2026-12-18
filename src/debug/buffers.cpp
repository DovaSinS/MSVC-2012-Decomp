// Flush all buffered debug output (STL stream iteration).
// build: /Zc:wchar_t-
#include <map>
#include <sstream>
#include <string>
#include "pool.h"

struct _iobuf;
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, UTCPoolAllocator<218, wchar_t> > WStream;
typedef std::map<_iobuf *, WStream, std::less<_iobuf *>, UTCPoolAllocator<218, std::pair<_iobuf *, WStream> > > StreamMap;
extern __declspec(thread) StreamMap *tls_6ac_map;

// @ 0x101c0430 open other: STL stream iteration and comparison; source shape not recovered
void __fastcall dbflushbuffers(void)
{
}
