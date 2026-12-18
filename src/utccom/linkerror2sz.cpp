extern "C" __declspec(dllimport) void __stdcall SysFreeString(unsigned short *s);
class CLinkError {
public:
    char field_0[4];
    unsigned short *text;
    int field_8;
    int valid;
    int field_10;
public:
    class XLinkError2 {
    public:
        virtual long __stdcall Sz(unsigned short **text);
    } error2;
};

// The text of a linker error. E_FAIL when there is none.
// @ 0x101b43e0 forced 0,2,4,5,1,3
long __stdcall CLinkError::XLinkError2::Sz(unsigned short **text)
{
    CLinkError *error = (CLinkError *)((char *)this - 0x14);
    if (!error->valid)
        return 0x80004005;
    if (*text)
        SysFreeString(*text);
    *text = error->text;
    return 0;
}
