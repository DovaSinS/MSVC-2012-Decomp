// One-word global initialisers from wpabu.obj. The address-named globals
// have no public names, so they carry their addresses; the wrapped global
// it names has a public name, and the functions carry their addresses.
class ValidateNoWorkerAccess {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagSYMLIST;
extern int g_103f9848, g_103f9854, g_103f9850, g_103f984c;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;

// @ 0x10295230 exact
void sub_10295230()
{
    g_103f9848 = 0x1004;
}

// @ 0x10295240 exact
void sub_10295240()
{
    g_103f9854 = 0xc020;
}

// @ 0x10295250 exact
void sub_10295250()
{
    g_103f9850 = 0xd020;
}

// @ 0x10295260 exact
void sub_10295260()
{
    g_103f984c = 0xe020;
}

// @ 0x10295270 exact
void sub_10295270()
{
    WpaEntryPointsBeingAddrTaken.value = 0;
}
