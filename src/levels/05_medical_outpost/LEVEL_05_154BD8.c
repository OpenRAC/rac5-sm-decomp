/* RAC5 role
 * Symbol: func_154BD8
 * Name: ActivateHealthCrate
 * Kind: descriptive
 * Subsystem: Crates / Health crate
 * Confidence: medium
 * Behavior: Finds the model entry with id 0x804865E2 on first use and keeps
 *   it in D_001F6524, clears the word at 0x10 of the placement record and the
 *   state byte of the object, and registers the collision proxy of the object
 *   with func_1BC418. Always returns 1.
 * Evidence: The class table names this function CrateHealth::activate. The
 *   entry is searched in the list of D_001F5E10 by the word at 0x24.
 *   func_1BC418 builds a box around the object and registers it for its link
 *   record in the holder D_003814C8. The use of the kept entry is not seen
 *   here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x154BD8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x154BD8 */
typedef struct Mod {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x1C];
} Mod;

typedef struct Mgr {
    char pad_00[0x34];
    Mod *mods;
    unsigned int nmods;
} Mgr;

typedef struct Rec {
    char pad_00[0x10];
    int field;
} Rec;

typedef struct Obj {
    char pad_00[0x45];
    char flag;
    char pad_46[0xE];
    Rec *rec;
} Obj;

extern Mgr *D_001F5E10;
extern Mod *D_001F6524;
extern char D_003814C8[];
extern void func_1BC418(char *a0, Obj *a1);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->nmods; i++) {
        if (D_001F5E10->mods[i].hash == hash)
            return &D_001F5E10->mods[i];
    }
    return 0;
}

int func_154BD8(Obj *object)
{
    Rec *rec = object->rec;

    if (D_001F6524 == 0)
        D_001F6524 = FindMod(0x804865E2);
    rec->field = 0;
    object->flag = 0;
    func_1BC418(D_003814C8, object);
    return 1;
}
