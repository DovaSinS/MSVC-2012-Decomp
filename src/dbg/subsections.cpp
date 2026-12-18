// build: /Ob1 /EHs-c-
#include "buffer.h"

struct tagSYMBOL;
struct CV_Line_t {
    unsigned long offset;
    unsigned long flags;
};
namespace CPPCollectionClasses {
template<> void Array<CV_Line_t, 256, PoolAlloc0>::Append(const CV_Line_t &);
}
__declspec(noreturn) void assert(const unsigned short *, int);
extern const unsigned short g_10027880[], g_100278d8[];
extern const unsigned char g_100165a0[4]; // zero padding

namespace DebugInfoClasses {
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::Array;

struct DebugSSectionWriter {
    tagSYMBOL *section;
    struct SectionBytes : Buffer<4096, PoolAlloc0> {
        unsigned count;
        SectionBytes() : count(0) {}
        void sub_10119330(unsigned long); // AppendDWord
    } bytes;
    Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
    DebugSSectionWriter(tagSYMBOL *);
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    unsigned long &LastSubsectionLength();
    void PadLastSubsection();
public:
    void db_signature();
};

// @ 0x100ffa30 exact
DebugSSectionWriter::DebugSSectionWriter(tagSYMBOL *sym)
    : section(sym), relocationCount(0)
{
}

// @ 0x100ffbb0 open frame: the build omits the stack word at entry and tail-jumps to assert instead of calling it in the cold block
void V7DebugSSectionWriter::db_signature()
{
    if (bytes.count)
        assert(g_10027880, 145);
    if (lastSubsection != ~0u)
        assert(g_10027880, 146);
    bytes.sub_10119330(4); // CV_SIGNATURE_C13
}

// @ 0x10119a10 open frame: the original reserves an extra stack word and keeps padding in edi instead of esi
void V7DebugSSectionWriter::PadLastSubsection()
{
    SectionBytes &buffer = bytes;
    unsigned padding = -buffer.count & 3;
    buffer.Append(g_100165a0, padding, 0);
    buffer.count += padding;
}

struct SubsectionHeader {
    unsigned long kind;
    unsigned long length;
};

// @ 0x101a90f0 forced 0,2/1
unsigned long &V7DebugSSectionWriter::LastSubsectionLength()
{
    if (lastSubsection == ~0u)
        assert(g_100278d8, 248);
    unsigned char *start = (unsigned char *)bytes.data + lastSubsection;
    return ((SubsectionHeader *)start)->length;
}

class DebugSLines {
    char field_0[0x544];
    unsigned length;
    Array<CV_Line_t, 256, PoolAlloc0> lines;
protected:
    void AddLineNumber(unsigned, unsigned long);
};

// @ 0x101a0570 open frame: only the stack allocation differs, two pushes for eight bytes instead of sub esp,0xc
void DebugSLines::AddLineNumber(unsigned line, unsigned long offset)
{
    CV_Line_t record;
    record.offset = offset;
    record.flags = (line & 0xffffff) | 0x80000000; // statement, no end-line delta
    lines.Append(record);
    length += sizeof(record);
}
}
