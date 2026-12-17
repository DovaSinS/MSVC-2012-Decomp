// build: ltcg
// UTF string comparison used by the DPC emitter.
extern "C" __declspec(dllimport) int __cdecl _mbscmp(const unsigned char *, const unsigned char *);

struct CompareUTFStrings {
    bool operator()(const unsigned char *a, const unsigned char *b);
};

// @ 0x1022a9e0 exact
bool CompareUTFStrings::operator()(const unsigned char *a, const unsigned char *b)
{
    return _mbscmp(a, b) < 0;
}
