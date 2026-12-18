#pragma once

struct tagRICHTYPE;
namespace TypeSystem {
struct Vftable;
class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    int IsAtEndOfFile();
    void SkipString();
    void SkipPadding();
    unsigned __int64 ReadUnsigned();
};

class Builder {
public:
    int field_0;
    const char *GetString(const char *&cursor);
    void LinkVftableAndOwner(Vftable *, tagRICHTYPE *);
};
}
