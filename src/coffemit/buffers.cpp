// build: /Ob1
// A section's in-memory file is backed by a ring of buffers.
#include "coffemit.h"
extern "C" __declspec(dllimport) void __cdecl free(void *);

struct FileBuffer {
    FileBuffer *next;
    unsigned long used;
    int field_8;
    char *data;
};

struct tagIFILE {
    FileBuffer *first;
    unsigned long size;
    FileBuffer *current;
};

void IfilePutNbytes(const char *, unsigned, int);
void IfileCopyToBufferOrFile(int, tagIFILE *, char *, unsigned);

// @ 0x10100a80 exact
void CoffWriteMbyte(const char *data, unsigned length)
{
    IfilePutNbytes(data, length, 0);
}

// @ 0x1011cb90 forced 0,2,3,1
unsigned long IfileSize(tagIFILE *file)
{
    return file->size + (file->current ? file->current->used : 0);
}

// @ 0x100f5990 open frame: LTCG keeps file in ecx across IfileSize, but still loads length from the stack where the original pushes ecx for the unused argument
int CoffCopySectionContent(void *section, char *buffer, unsigned length)
{
    tagIFILE *file = ((tagCOFF_PHYSSECT *)section)->file;
    unsigned long size = IfileSize(file);
    IfileCopyToBufferOrFile(0, file, buffer, length);
    return size;
}

// @ 0x100f65b0 exact
void IfileDeleteBuffers(tagIFILE *file)
{
    FileBuffer *buffer = file->first;
    if (buffer) {
        FileBuffer *start = buffer;
        do {
            buffer = buffer->next;
            free(buffer->data);
        } while (buffer != start);
    }
}

// @ 0x100f6590 exact
void CoffDeleteSection(tagCOFF_VIRTSECT *section)
{
    if (section->physical && section->physical->file)
        IfileDeleteBuffers(section->physical->file);
}
