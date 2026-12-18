// Compiler and CRT support routines that live in c2.dll but are hand-written assembly in the runtime.

// @ 0x101b59f5 open other: a compiler-generated SEH epilogue, not expressible in C++
void __fastcall sub_101b59f5() { }

// @ 0x102557b8 open other: a compiler-generated SEH epilogue with a stack-cookie check, not expressible in C++
void __fastcall sub_102557b8() { }

// @ 0x10255c69 open other: the CRT's hand-written __ftol2_pentium4 routine, not expressible in C++
void __fastcall sub_10255c69() { }

// @ 0x10255c7c open other: the CRT's hand-written __ftol2_sse_excpt routine, not expressible in C++
void __fastcall sub_10255c7c() { }

// @ 0x10255c96 open other: the CRT's hand-written __ftol2 routine, not expressible in C++
void __fastcall sub_10255c96() { }
