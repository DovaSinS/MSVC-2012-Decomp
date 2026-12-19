// build: /Oy
#include "record_layout.h"

namespace DebugInfoClasses {
// @ 0x10119b10 exact
void DebugSSubsection::GenerateReloc(int kind, tagSYMBOL *symbol, tagSYMBOL *target)
{
    __declspec(align(8)) Relocation record = {kind, bytes.Count(), symbol, target};
    relocations.Append(record);
}
}
