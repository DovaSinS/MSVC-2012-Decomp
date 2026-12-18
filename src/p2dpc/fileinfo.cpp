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
#pragma pack(push, 1)
namespace folder_encoder_details {

struct EncodedData {
    int field_0;
    bool Decode();                          // 0x1022cc90, ?Decode@EncodedData@folder_encoder_details@@QAE_NXZ
};

struct EncodedFileInfo {
    char pad_0[0xe];
    EncodedData data;                       // 0xe
    char pad_12[6];
    const void *field_18;                   // 0x18
    const void *GetFileData(int *out);
};

} // namespace folder_encoder_details
#pragma pack(pop)

// @ 0x10234130 exact
const void *folder_encoder_details::EncodedFileInfo::GetFileData(int *out)
{
    if (data.Decode()) {
        if (out)
            *out = data.field_0;
        return field_18;
    }
    return 0;
}
