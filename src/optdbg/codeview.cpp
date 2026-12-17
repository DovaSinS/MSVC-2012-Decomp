// CodeView debug-info encoding helpers (optdbg.obj).

// @ 0x101dbd30 exact
namespace CodeViewInfo {
unsigned EncodeSignedInt32(int x)
{
    if (x >= 0)
        x <<= 1;
    else
        x = (-x << 1) | 1;
    return (unsigned)x;
}
}
