/* RAC5 role
 * Symbol: func_1A8E98
 * Name: GetOrCreateOwnedObject
 * Kind: descriptive
 * Subsystem: Actors / Pool
 * Confidence: medium
 * Behavior: Finds the set with class id 0x7D98850E and searches its objects
 *   for one whose record points to the given owner, considering only enabled
 *   objects unless a global flag allows all. It raises the reference count of
 *   the object's shared part if the object was not in use, marks it in use and
 *   returns it. Without a match it creates a new object, stores the owner in
 *   its record and returns it, or returns 0.
 * Evidence: func_076150 is the creation call used throughout the level with
 *   the same last argument 0xFF. LEVEL_01 0x1B3608 stores the result in the
 *   owner's data and passes a global object as the owner, probably the player;
 *   what kind of object the class id names is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1A8E98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1A8E98 */
typedef struct Ref {
    char pad_00[0x40];
    unsigned short refs;
} Ref;

typedef struct Obj {
    char pad_00[0x40];
    Ref *ref;
    char pad_44[0x14];
    void **slot;
    char pad_5C[8];
    int flags;
    char pad_68[0x18];
} Obj;

typedef struct Mod {
    char pad_00[0xC];
    Obj *objs;
    char pad_10[0x14];
    unsigned int hash;
    char pad_28[8];
    int nobjs;
    char pad_34[0x10];
} Mod;

typedef struct Mgr {
    char pad_00[0x34];
    Mod *mods;
    unsigned int nmods;
} Mgr;

extern Mgr *D_001F5990;
extern unsigned char D_001F7DDC;
extern Obj *func_076150(Mod *mod, unsigned int key, void *owner, int slot);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->nmods; i++) {
        if (D_001F5990->mods[i].hash == hash)
            return &D_001F5990->mods[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int hash, unsigned int key, void *owner, int slot)
{
    Mod *mod = FindMod(hash);

    if (mod == 0)
        return 0;
    return func_076150(mod, key, owner, slot);
}

static __inline__ void SetInUse(Obj *o, int on)
{
    if ((o->flags & 1) != on) {
        if (o->ref != 0) {
            if (on)
                o->ref->refs++;
            else
                o->ref->refs--;
        }
    }
    o->flags = (o->flags & ~1) | on;
}

Obj *func_1A8E98(void *owner)
{
    Mod *mod;
    Obj *o;
    Obj *end;

    mod = FindMod(0x7D98850E);
    if (mod == 0)
        return 0;
    end = mod->objs + mod->nobjs;
    for (o = mod->objs; o != end; o++) {
        if (((o->flags & 7) == 1 || D_001F7DDC != 0) && *o->slot == owner) {
            SetInUse(o, 1);
            return o;
        }
    }
    o = Create(0x7D98850E, 0, 0, 0xFF);
    if (o != 0)
        *o->slot = owner;
    return o;
}
