// getattr.obj: parse a packed length into a TupleType.

class TupleType {
public:
    unsigned bits;
    ~TupleType() {}
};

struct InitType {
    TupleType t;
    void Init(int, int, void *);
};

extern const TupleType g_103e7378;
extern const TupleType g_103e737c;
extern const TupleType g_103e7380;
extern const TupleType g_103e7384;
extern const TupleType g_103e7388;
extern const TupleType g_103e738c;
extern const TupleType g_103e7390;

// @ 0x101c2b90 open layout: the original places the seven case-value blocks before the Init default block; the build places the default first
TupleType ParsePackLength(unsigned long n, unsigned short b, unsigned short c)
{
    InitType init;
    TupleType result = g_103e7378;
    switch (n) {
    case 8:  result = g_103e7378; break;
    case 16: result = g_103e737c; break;
    case 17: result = g_103e7380; break;
    case 18: result = g_103e7384; break;
    case 29: result = g_103e7388; break;
    case 30: result = g_103e738c; break;
    case 31: result = g_103e7390; break;
    default:
        init.Init(6, 8, &result);
        result = init.t;
        break;
    }
    (void)b; (void)c;
    return result;
}
