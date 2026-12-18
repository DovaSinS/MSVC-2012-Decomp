// Emitting the collected debug sections.
#include "dbg.h"

namespace DebugInfoClasses {

struct DebugSSectionWriter {
    unsigned char field_0[0x1430];
    DebugSSectionWriter *next;             // at 0x1430

    void sub_10119a10();                    // PadLastSubsection
    unsigned sub_101198d0();               // EmitSection
    void sub_101b2dc0(unsigned);            // scalar deleting destructor
};

}

struct DbgInfo {
    unsigned char field_0[0x104];
    DebugInfoClasses::DebugSSectionWriter *head;  // at 0x104
};

// @ 0x101bf2c0 open frame: the original saves ecx in the prologue and passes ecx (not the constant 1) to the deleting destructor
extern "C" void __fastcall DbgEmitDebugInfo(DbgInfo *info)
{
    DebugInfoClasses::DebugSSectionWriter *w = info->head;
    while (w) {
        w->sub_10119a10();
        w->sub_101198d0();
        w->sub_101b2dc0(1);
        w = w->next;
    }
    info->head = 0;
}
