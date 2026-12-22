/* RAC5 role
 * Symbol: func_1603D8
 * Name: ActivateHealthCrate
 * Kind: descriptive
 * Subsystem: Crates / Health crate
 * Confidence: medium
 * Behavior: Finds the model entry with id 0x804865E2 on first use and keeps
 *   it in D_002074EC, clears the word at 0x10 of the placement record and the
 *   state byte of the object, and registers the collision proxy of the object
 *   with func_1CD008. Always returns 1.
 * Evidence: The class table names this function CrateHealth::activate. The
 *   entry is searched in the list of D_00206D90 by the word at 0x24.
 *   func_1CD008 builds a box around the object and registers it for its link
 *   record in the holder D_00395728. The use of the kept entry is not seen
 *   here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1603D8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1603D8 */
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

extern Mgr *D_00206D90;
extern Mod *D_002074EC;
extern char D_00395728[];
extern void func_1CD008(char *a0, Obj *a1);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->nmods; i++) {
        if (D_00206D90->mods[i].hash == hash)
            return &D_00206D90->mods[i];
    }
    return 0;
}

int func_1603D8(Obj *object)
{
    Rec *rec = object->rec;

    if (D_002074EC == 0)
        D_002074EC = FindMod(0x804865E2);
    rec->field = 0;
    object->flag = 0;
    func_1CD008(D_00395728, object);
    return 1;
}
