// build: /Zc:wchar_t- /Oi
#include <wchar.h>

struct tagPDBFILELIST {
    tagPDBFILELIST *next;
    unsigned short *filename;
};

// @ 0x10194620 forced 0,1,2,3,5,4; reg t86 eax; reg t84 eax
unsigned long ModEnumerateOneExternalFilename(tagPDBFILELIST *file, unsigned short *buffer, unsigned size)
{
    unsigned long needed = 0;
    if (!buffer)
        needed = wcslen(file->filename) + 3;
    else {
        // A four-byte record type precedes the terminated UTF-16 name.
        *(unsigned long *)buffer = 2;
        wcscpy_s(buffer + 2, size - 2, file->filename);
    }
    return needed;
}
