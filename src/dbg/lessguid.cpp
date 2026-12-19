#include <string.h>
struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &a, const _GUID &b) const;
    };
};

// Orders GUIDs by their bytes.
// @ 0x101b30b0 exact
bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}
