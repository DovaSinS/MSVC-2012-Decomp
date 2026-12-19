struct _iobuf {
    char field_0[0x20];
};
extern "C" __declspec(dllimport) _iobuf *__cdecl __iob_func();
int IsStdoutConsole();
int IsStderrConsole();

// Whether stdout or stderr is a console.
// @ 0x10194430 open layout: the plain build drops an xor eax, eax where one block falls into the next; byte-exact with the block order 0,2,1,3 forced
int IsConsole(_iobuf *file)
{
    if (file == &__iob_func()[1])
        return IsStdoutConsole();
    if (file == &__iob_func()[2])
        return IsStderrConsole();
    return 0;
}
