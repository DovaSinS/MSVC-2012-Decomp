// Dispatch over loop kinds in the loop unroller (lur.obj).
#include "lur.h"

int __fastcall LurUnrollDoLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func);
void __fastcall LurFreeModifiedList(tagLOOP *loop);
void __fastcall InterfInfoFixupProcessLoop(tagLOOP *loop);
void __fastcall LurUnrollReduction(tagFUNC *func, tagLOOP *loop);
int __fastcall LurTransformDoLoopWithOneIfIteration(tagLOOP *loop);
void __fastcall LurUnrollWhileLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func);
int __fastcall LurUnrollDoWhileLoop(tagLOOP *loop, tagFUNC *func);

extern __declspec(thread) int tls_efa0;
extern __declspec(thread) int tls_ef98;
extern __declspec(thread) int tls_ef90;

struct LurKind { int kind; };

// @ 0x1015b780 open other: case bodies and registers match, but c2 checks case 1 first with `dec` here while the original compares with 7 first and decrements; the profile chose the reverse comparison order
int __fastcall LurUnrollLoop(tagFUNC *func, tagLOOP *loop)
{
    int result = 0;
    if (loop->nested)
        return 0;
    if (!loop->lur)
        return 0;
    switch (((LurKind *)loop->lur)->kind) {
    case 7:
        break;
    case 6:
        if (tls_efa0 != result) {
            LurUnrollWhileLoop(loop, loop->lur, func);
            result = 1;
        }
        break;
    case 5:
        InterfInfoFixupProcessLoop(loop);
        break;
    case 4:
        if (tls_ef90 != result)
            result = LurUnrollDoWhileLoop(loop, func);
        break;
    case 3:
        if (tls_ef98 != result)
            LurUnrollReduction(func, loop);
        break;
    case 2:
        break;
    case 1:
        LurTransformDoLoopWithOneIfIteration(loop);
        break;
    default:
        break;
    }
    LurFreeModifiedList(loop);
    if (result)
        result = LurUnrollDoLoop(loop, loop->lur, func);
    return result;
}
