class CStream {
    int (*write)(const void *data, unsigned long size);
    int field_8;
    unsigned long written;
public:
    virtual long __stdcall Write(const void *data, unsigned long size, unsigned long *count);
};

// IStream::Write through the stream's own function. E_FAIL when that fails.
// @ 0x101b23c0 forced 0,2,3,1
long __stdcall CStream::Write(const void *data, unsigned long size, unsigned long *count)
{
    if (!write(data, size))
        return 0x80004005;
    *count = written;
    return 0;
}
