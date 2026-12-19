// build: /Ob1
#include "type_builder.h"

struct tagILMAP { char *cursor, *start; };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;
    tagOBJMAPLIST *objects;
    char field_25c[0x30];
    tagILMAP debugIL;
    char field_294[0xbc];
    int field_350, field_354;
    char field_358[0x30];
    unsigned flags;
    char field_38c[12];
    unsigned char flags_398;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, P2IsCOM, Fcvtcil, PogoMasterFlag;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
enum tagMEMPOOL { RecordPool = 38, SymbolPool = 39 };
void freemem(tagMEMPOOL);

namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;

// @ 0x10134fd0 forced 0,12,13,1,2,3,4,5,6,7,8,9,11,10
int Builder::ShouldBuildTypes(tagMOD *mod)
{
    if (!field_0 || !Ltcg.value || !P2IsCOM.value || Fcvtcil.value || PogoMasterFlag.value)
        return 0;
    if ((mod->flags & 4) || !mod->field_354 || (mod->flags_398 & 3))
        return 0;
    if (!(mod->flags & 8) || (!mod->field_350 && !fEasyDebugHelper.value))
        return 0;
    return 1;
}

// @ 0x10134e80 open 100% frame: saves esi and edi after the enabled check instead of around it
void Builder::BuildTypesForModule(tagMOD *mod)
{
    if (!field_0)
        return;
    if (ShouldBuildTypes(mod)) {
        tagILMAP *map = ModGetILMap(&mod->debugIL, mod->files, mod->objects, 4);
        char *saved = map->cursor;
        map->cursor = map->start;
        WalkRecordsInDebugIL(map, mod);
        map->cursor = saved;
        freemem(RecordPool);
    } else {
        DestroyTypes();
        freemem(SymbolPool);
    }
}
}
