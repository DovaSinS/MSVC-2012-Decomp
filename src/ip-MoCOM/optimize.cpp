struct tagFUNC;
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;
};
extern __declspec(thread) tagSYMBOL *tls_dd24;

// @ 0x101367f0 exact
void enop_v()
{
}

namespace MoCOM {
void FixLineNumbers(tagFUNC *);

// @ 0x1017b6b0 open frame: the build tail-calls FixLineNumbers instead of reserving a stack word across the call
void OptimizeFunction(tagFUNC *func)
{
    if (!tls_dd24 || !(tls_dd24->flags & 0x8000000))
        FixLineNumbers(func);
}
}
