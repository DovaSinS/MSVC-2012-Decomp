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
