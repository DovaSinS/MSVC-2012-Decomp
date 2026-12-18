// The DPC debug-info generator: turns collected symbols into CodeView records.
namespace OptDbg {
struct CDbgInfoGenerator {
protected:
    void GenerateSLocalSyms();
};
}

namespace DebugInfoClasses {

struct CDPCDbgInfoGenerator : OptDbg::CDbgInfoGenerator {
    void EmitDebugInfo();
    void GenerateEntryPointAnnotation();
    void GenerateIsAliasedShaderAnnotation();
protected:
    void GenGlobalBufferSyms();
    void GenSymTagMapSym();
};

// @ 0x1023e670 exact
void CDPCDbgInfoGenerator::EmitDebugInfo()
{
    GenerateSLocalSyms();
    GenGlobalBufferSyms();
    GenerateEntryPointAnnotation();
    GenerateIsAliasedShaderAnnotation();
    GenSymTagMapSym();
}

} // namespace DebugInfoClasses
