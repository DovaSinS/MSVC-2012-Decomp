// build: /Oi
#include <string.h>

// A dollar suffix orders contributions within the same section.
// @ 0x10191570 forced 0,1,2,3,7/4,5,6
int IsSegmentType(const char *name, const char *type)
{
    unsigned length = strlen(type);
    if (strncmp(name, type, length))
        return 0;
    char suffix = name[length];
    if (!suffix)
        return 1;
    return suffix == '$';
}
