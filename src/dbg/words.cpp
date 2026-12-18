// CodeView symbol records store words least significant byte first.
#include "buffer.h"

namespace DebugInfoClasses {

template<int N>
class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short word);
    void AppendDWord(unsigned long value);
};

template<int N>
void SymbolBuffer<N>::AppendWord(unsigned short word)
{
    const unsigned char *bytes = (const unsigned char *)&word;
    this->Append(bytes[0]);
    this->Append(bytes[1]);
}

// @ 0x10119a70 exact
template void SymbolBuffer<4096>::AppendWord(unsigned short);
// @ 0x1011a540 exact
template void SymbolBuffer<1024>::AppendWord(unsigned short);

// @ 0x10119330 exact
void SymbolBuffer<4096>::AppendDWord(unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    AppendWord(words[0]);
    AppendWord(words[1]);
}

}
