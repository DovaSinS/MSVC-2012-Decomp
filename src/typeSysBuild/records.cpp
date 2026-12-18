// Reading CodeView records and their variable-length fields.
#include "type_builder.h"

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

struct lfEasy;
struct lfVftable;

namespace TypeSystem {

class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    int IsAtEndOfFile();
    void SkipString();
    unsigned __int64 ReadUnsigned();
};

// @ 0x10130660 exact
int TRReader::IsAtEndOfFile()
{
    return cursor >= end;
}

// @ 0x10131fb0 exact
void TRReader::SkipString()
{
    cursor += strlen(cursor) + 1;
}

// A virtual base leaf ends in two encoded numeric offsets.
// @ 0x101acbd0 exact
void SkipVirtualBaseClassLeaf(TRReader *reader)
{
    reader->cursor += 12;
    reader->ReadUnsigned();
    reader->ReadUnsigned();
}

// @ 0x10190c50 exact
const char *Builder::GetString(const char *&cursor)
{
    const char *start = cursor;
    if (*start) {
        const char *end = start;
        do {
            ++end;
        } while (*end);
        cursor = end;
    }
    ++cursor;
    return start;
}

class PdbTRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
    virtual const lfVftable *GetVftableRecord(unsigned id);
};

// @ 0x1012fd50 exact
const lfVftable *PdbTRP::GetVftableRecord(unsigned id)
{
    int size;
    return (const lfVftable *)GetTypeRecord(id, &size);
}

// CodeView indices below 0x1000 denote primitive types.
struct TypeRecord {
    const lfEasy *record;
    int size;
};

class RecordProvider {
    char field_4[0x10];
protected:
    TypeRecord **records;
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
};

class ILTRP : public RecordProvider {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
};

class MergedTRP : public RecordProvider {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size);
};

// @ 0x10131d90 forced reg t135 esi
const lfEasy *ILTRP::GetTypeRecord(unsigned id, int *size)
{
    TypeRecord *table = *records;
    const TypeRecord &entry = table[id - 0x1000];
    *size = entry.size;
    return entry.record;
}

// @ 0x101331c0 exact
const lfEasy *MergedTRP::GetTypeRecord(unsigned id, int *size)
{
    const TypeRecord &entry = (*records)[id - 0x1000];
    const lfEasy *record = entry.record;
    *size = entry.size;
    return record;
}

}
