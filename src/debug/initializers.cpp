// One-word global initialisers from debug.obj: each clears the wrapped
// global it names. The functions carry their addresses. The std object
// initialiser stores its vftable and registers its destructor thunk with
// _OurAtExit (dll.obj) by address, as in imeta/initializers.cpp: the
// public C name would mangle as @_OurAtExit@4 as __fastcall.
extern char g_100279e8[], g_10027974[];
void __fastcall sub_101a60e0(void (*fn)());
void sub_102977f0();
namespace std {
class _Iostream_error_category {};
template <class T> class _Error_objects {
public:
    static _Iostream_error_category _Iostream_object;
};
} // namespace std
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> DbLogFilename;
extern volatile int g_103e707c;

// @ 0x102561f0 exact
void sub_102561f0()
{
    // The std iostream error object gets its derived vftable; the thunk
    // at 0x102977f0 restores the base vftable at exit.
    *(void **)&std::_Error_objects<int>::_Iostream_object = g_100279e8;
    sub_101a60e0(sub_102977f0);
}

// @ 0x10256210 exact
void sub_10256210()
{
    DbLogFilename.value = 0;
}

// @ 0x10256220 exact
void sub_10256220()
{
    g_103e707c = 0;
}

// @ 0x102977f0 exact
void sub_102977f0()
{
    *(void **)&std::_Error_objects<int>::_Iostream_object = g_10027974;
}
