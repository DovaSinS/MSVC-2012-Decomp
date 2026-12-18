namespace DebugInfoClasses {
template <int N> class SymbolBuffer {
public:
    void AppendWord(unsigned short value);
};
class DebugSSymbols {
    char field_0[8];
    SymbolBuffer<1024> buffer;
    void db_blockend();
};

// Writes the symbol record that ends a block: its length (2) and its kind (6).
// @ 0x100fef00 exact
void DebugSSymbols::db_blockend()
{
    buffer.AppendWord(2);
    buffer.AppendWord(6);
}
}
