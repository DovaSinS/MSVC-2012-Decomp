// src/include/p2dpc.h as main has it; files written against that version build with this one
// Types and class declarations for p2dpc.obj. The member signatures are the public names of cl 17.00.61030.
#pragma once
#include "tuple.h"

struct ptrInfo;
struct ID3D10Blob;
struct CFInfo;

// The base type of a tuple operand, as an enum type rather than a plain integer.
enum BASE_TYPE_ID_TYPE {
    BT_INVALID,
};

class HLSLEmitter {
private:
    virtual void GenInterlockedOp(int, tagSYM*, Tuple*);
    virtual void GenMathMemOpProlog(Tuple*);
    virtual void GenTextureRead(int, unsigned int, const ptrInfo&, Tuple*, unsigned int, unsigned int,
                                BASE_TYPE_ID_TYPE, unsigned int);
    virtual void GenTextureWrite(int, unsigned int, const ptrInfo&, Tuple*, unsigned int, unsigned int,
                                 BASE_TYPE_ID_TYPE, unsigned int);
    void GenInterlockedMethodForClass(unsigned short, const ptrInfo&);
    void GenBufferDecl();
    void GenBufferInterfaceDecls();
    void GenBufferInterfaceClasses();
};

class DPCCodeEmitter {
public:
    DPCCodeEmitter(tagFUNC*);
    void CollectControlFlowInformation();
protected:
    void GenDeclFromBaseSym(tagSYM*);
    void GenDeclForSymUsingArray(tagSYM*, int);
    void GenDecls();
    void GenVar(Tuple*, int, int, int, int);
    void GenWriteDouble(Tuple*, Tuple*, const char*, unsigned int);
    void GenSideEffectsForSym(tagSYM*);
    void GenSideEffects();
    void GenTagOp(Tuple*);
    void GenOp(Tuple*, int);
    void GenOpCmp(Tuple*, int, int, int);
    void GenBufferMemOpMacros();
    void GenBlock(tagBLOCK*);
    void LowerIntrinsics(int, Tuple*);
    template<int N> void GenMemoryOp(Tuple*, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
};

class PointsToAnalysis {
private:
    struct TAddrOf;
public:
    void AddressOfPropagation();
    void Preprocess();
    void Analyze();
private:
    void AddressOfPropagationPhase1();
    void WalkSrcs(tagSYM*, Tuple*, int, int);
    void ProcessInstrForAddrOfPropagation(Tuple*, TAddrOf*);
    static void ReplaceMemsetMemcpy(Tuple*);
};

class ShaderDescriptor {
private:
    void SetShaderProperties(ID3D10Blob*);
};
