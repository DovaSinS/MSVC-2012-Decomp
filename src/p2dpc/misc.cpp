// Miscellaneous p2dpc entry points and the shader-descriptor helper.
#include "fleet/p2dpc_main.h"

// @ 0x1022cb00 open other: needs the tagFUNC field layout and context error checks
void DPProcessStubBufferInfoAndContextErrorCheck(tagFUNC *) {}

// @ 0x10237300 open other: needs the thread-local symbol flags and their exact offsets
void UseDwordAddressingMode(tagFUNC *) {}

// @ 0x10236d50 open other: needs the ID3D10Blob reflection calls and string globals
void ShaderDescriptor::SetShaderProperties(ID3D10Blob *) {}
