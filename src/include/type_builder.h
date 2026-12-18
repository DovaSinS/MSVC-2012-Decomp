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
    Builder();
    int field_0; // Type optimization enabled (!NoTypeOpt).
    int field_4, field_8, field_c, field_10, field_14, field_18;
    const char *GetString(const char *&cursor);
    void LinkVftableAndOwner(Vftable *, tagRICHTYPE *);
};
}
