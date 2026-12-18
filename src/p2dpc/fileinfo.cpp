// Encoded file info helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

#pragma pack(push, 1)
namespace folder_encoder_details {
struct EncodedData { bool Decode(); };
class EncodedFileInfo {
    EncodedData base;
    char pad[0xa - sizeof(EncodedData)];
    const char *filename;                       // +0xa, deliberately unaligned
public:
    const char *GetFileName();
};
}
#pragma pack(pop)

// @ 0x10234160 exact
const char *folder_encoder_details::EncodedFileInfo::GetFileName()
{
    if (base.Decode()) return filename;
    return 0;
}
