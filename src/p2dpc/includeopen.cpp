enum _D3D_INCLUDE_TYPE;
struct EncodedFileInfo {
    const char *__thiscall GetFileName();
    const void *__thiscall GetFileData(int *);
};
extern "C" int __cdecl _strcmpi(const char *, const char *);

struct IntrinsicsIncludeHandler {
    int pad;
    EncodedFileInfo *items;   // 0x4
    int count;                // 0x8
    virtual long __stdcall Open(_D3D_INCLUDE_TYPE, const char *, const void *, const void **, unsigned *);
};

// @ 0x10235380 open regalloc: original keeps index in esi and byte offset in ebx; this build uses different registers.
long __stdcall IntrinsicsIncludeHandler::Open(_D3D_INCLUDE_TYPE type, const char *name, const void *parent, const void **data, unsigned *size)
{
    for (int i = 0; i < count; ++i) {
        EncodedFileInfo *item = (EncodedFileInfo *)((char *)items + i * 0x1c);
        const char *fn = item->GetFileName();
        if (fn && _strcmpi(fn, name) == 0) {
            int len = 0;
            const void *p = item->GetFileData(&len);
            *data = p;
            if (p) {
                *size = (unsigned)len;
                return 0;
            }
            return 0x80004005;
        }
    }
    return 0x80004005;
}
