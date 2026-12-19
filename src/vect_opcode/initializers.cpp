// Global initialiser thunks from vect_opcode.obj: the caller presets ecx
// with the object, and each thunk tail-calls its constructor.
class VectorOpcodeTable {
public:
    VectorOpcodeTable();
};
class VectorOpcodeTableMD {
public:
    VectorOpcodeTableMD();
};

// @ 0x102951b0 exact
void __fastcall sub_102951b0(VectorOpcodeTable *self)
{
    self->VectorOpcodeTable::VectorOpcodeTable();
}

// @ 0x102951c0 exact
void __fastcall sub_102951c0(VectorOpcodeTableMD *self)
{
    self->VectorOpcodeTableMD::VectorOpcodeTableMD();
}
