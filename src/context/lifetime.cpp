struct tagMOD;
struct _iobuf;
class WARNING_TABLE;
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct char_traits;
template<class T> struct less;
template<class K, class V> struct pair;
template<class C, class Traits, class Alloc> class basic_stringstream;
template<class K, class V, class Compare, class Alloc> class map;
}

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;
typedef std::map<_iobuf *, DiagnosticStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > StreamMap;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
struct CContext {
    char field_0[0x6a4];
    StreamMap *streams;
    WarningMap *warnings;
    char field_6ac[0x3c];
    int field_6e8, field_6ec;
};
extern __declspec(thread) CContext tlsContext;
extern "C" void *__cdecl memset(void *, int, unsigned);
template<class T> T *HeapAllocate();
template<class T> void HeapDelete(T *);

// @ 0x100fa810 exact
void InitNoResetContextMembers(CContext *context)
{
    context->streams = HeapAllocate<StreamMap>();
    context->warnings = HeapAllocate<WarningMap>();
    context->field_6e8 = 0;
    context->field_6ec = 0;
}

// @ 0x100fa7e0 exact
void AllocateContext()
{
    CContext *context = &tlsContext;
    memset(context, 0, sizeof(*context));
    InitNoResetContextMembers(context);
}

// @ 0x100fa110 exact
void FreeContext()
{
    CContext *context = &tlsContext;
    HeapDelete(context->warnings);
    HeapDelete(context->streams);
}
