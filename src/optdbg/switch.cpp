// CodeViewInfo::BinaryAnnotation::SwitchFile (optdbg.obj).
#include "fleet/optdbg_s038.h"

// @ 0x101dced0 open frame: the original reserves a 4-byte stack slot (push ecx/pop ecx) that the compiler optimizes away here
bool CodeViewInfo::BinaryAnnotation::SwitchFile(unsigned long file)
{
    if (file == field_10)
        return false;
    CodeViewInfo::BinaryAnnotation *self = this;
    self->Encode(5);
    self->Encode(file);
    return true;
}
