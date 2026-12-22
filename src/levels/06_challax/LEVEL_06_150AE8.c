/* RAC5 role
 * Symbol: func_150AE8
 * Name: ActivateHealthCrate
 * Kind: descriptive
 * Subsystem: Crates / Health crate
 * Confidence: medium
 * Behavior: Finds the model entry with id 0x804865E2 on first use and keeps
 *   it in D_001F60B4, clears the word at 0x10 of the placement record and the
 *   state byte of the object, and registers the collision proxy of the object
 *   with func_1B9470. Always returns 1.
 * Evidence: The class table names this function CrateHealth::activate. The
 *   entry is searched in the list of D_001F5990 by the word at 0x24.
 *   func_1B9470 builds a box around the object and registers it for its link
 *   record in the holder D_003823B0. The use of the kept entry is not seen
 *   here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x150AE8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x150AE8 */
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

extern Mgr *D_001F5990;
extern Mod *D_001F60B4;
extern char D_003823B0[];
extern void func_1B9470(char *a0, Obj *a1);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->nmods; i++) {
        if (D_001F5990->mods[i].hash == hash)
            return &D_001F5990->mods[i];
    }
    return 0;
}

int func_150AE8(Obj *object)
{
    Rec *rec = object->rec;

    if (D_001F60B4 == 0)
        D_001F60B4 = FindMod(0x804865E2);
    rec->field = 0;
    object->flag = 0;
    func_1B9470(D_003823B0, object);
    return 1;
}
