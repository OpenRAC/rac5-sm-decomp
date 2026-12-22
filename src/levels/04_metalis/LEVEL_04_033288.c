/* RAC5 role
 * Symbol: func_033288
 * Name: SpawnSlotPair
 * Kind: descriptive
 * Subsystem: Actors / Spawn
 * Confidence: medium
 * Behavior: For each of the owner's two slots, looks up the set with id
 *   0xC3237B9B, creates an object from it with the key taken from a two-entry
 *   table, and stores the object, or null, in the slot. A created object gets
 *   a flag bit set and receives the owner and the two arguments of the call.
 * Evidence: func_07F9D0 is the creation call used by other spawn functions
 *   of the level, D_00227488 supplies the two keys and D_00231740 the
 *   transform argument, and func_163378 stores the owner, the second word and
 *   a state byte in the new object. The meaning of flag 0x20 is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x033288; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x033288 */
typedef struct Rec {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} Rec;

typedef struct List {
    char pad_00[0x34];
    Rec *recs;
    unsigned int count;
} List;

typedef struct Obj {
    char pad_00[0x64];
    unsigned int flags;
} Obj;

typedef struct Data {
    char pad_00[4];
    Obj *slots[2];
} Data;

typedef struct Owner {
    char pad_00[0x58];
    Data *data;
} Owner;

extern List *D_002201B0;
extern unsigned int D_00227488[];
extern char D_00231740[];

extern Obj *func_07F9D0(Rec *rec, unsigned int key, char *m, int flags);
extern void func_163378(char *object, int first, int second, int state);

static __inline__ Rec *FindRec(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->recs[i].id == id)
            return &D_002201B0->recs[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int id, unsigned int key, char *m, int flags)
{
    Rec *rec = FindRec(id);

    if (rec == 0)
        return 0;
    return func_07F9D0(rec, key, m, flags);
}

void func_033288(Owner *o, int a1, int a2)
{
    unsigned int i;
    Data *data = o->data;
    Obj *obj;

    for (i = 0; i < 2; i++) {
        obj = Create(0xC3237B9B, D_00227488[i], D_00231740, 0xFF);
        data->slots[i] = obj;
        if (obj != 0) {
            obj->flags |= 0x20;
            func_163378((char *)data->slots[i], (int)o, a1, a2);
        }
    }
}
