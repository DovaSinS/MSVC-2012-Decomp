extern "C" __declspec(dllimport) void __stdcall SysFreeString(unsigned short *s);
extern "C" __declspec(dllimport) unsigned short *__stdcall SysAllocString(const unsigned short *s);
enum __MIDL___MIDL_itf_objint_0000_0022_0001 { LINKERROR_0 };
class CLinkError {
    __MIDL___MIDL_itf_objint_0000_0022_0001 kind;
    unsigned __int64 address;
    unsigned __int64 size;
    unsigned short *text;
    int field_1c;
    int isSet;
public:
    void Set(__MIDL___MIDL_itf_objint_0000_0022_0001 newKind, unsigned __int64 newAddress, unsigned __int64, unsigned short *newText, unsigned long);
};

// Keeps a link error with a copy of its text.
// @ 0x10194b60 exact
void CLinkError::Set(__MIDL___MIDL_itf_objint_0000_0022_0001 newKind, unsigned __int64 newAddress, unsigned __int64, unsigned short *newText, unsigned long)
{
    kind = newKind;
    address = newAddress;
    size = 0;
    SysFreeString(text);
    text = SysAllocString(newText);
    field_1c = 0;
    isSet = 1;
}
