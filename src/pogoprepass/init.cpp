// One-time setup of the prepass.
extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetSimpleData();
    __declspec(dllimport) void *__stdcall PogoDbGetValueData();
}

extern void *g_103fa258;
extern void *g_103fa25c;

void __fastcall PogoPrepAllocNodeArray();

// @ 0x10218f30 open frame: the original reserves a 4-byte stack slot (push ecx / pop ecx) around the calls and does not tail-call PogoPrepAllocNodeArray; the build drops both
void __fastcall PogoPrepInit()
{
    g_103fa258 = PogoDbGetSimpleData();
    g_103fa25c = PogoDbGetValueData();
    PogoPrepAllocNodeArray();
}
