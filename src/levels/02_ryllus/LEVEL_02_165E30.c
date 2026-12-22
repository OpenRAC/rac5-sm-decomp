/* RAC5 role
 * Symbol: func_165E30
 * Name: CBEnterCutsceneActivate
 * Kind: descriptive
 * Subsystem: Cutscenes / Trigger callback
 * Confidence: high
 * Behavior: Activation callback of a cutscene trigger. Turns the resource
 *   offsets of its data record into pointers by adding the resource base. It
 *   returns 0 when the first offset is zero or when either of the next two is
 *   zero or points to an empty resource. Two further offsets are optional. It
 *   then relocates and checks the embedded condition record, clears the state
 *   byte of the object and returns 1.
 * Evidence: The class callback table names this slot
 *   CBEnterCutscene::activate. The base is the global D_0021BD54, func_030128
 *   relocates the record at 0x20 and func_030188 validates it. A resource
 *   counts as empty when its word at 0x40 is zero; what that word holds is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x165E30; one complete USA placement
 */

/* LEVEL_02.REL:0x165E30 */
typedef struct Res {
    char pad_00[0x40];
    int field_40;
} Res;

typedef struct Rec {
    Res *first;
    char pad04[4];
    Res *third;
    Res *second;
    char pad10[0xC];
    int f1C;
    char pad20[0x38];
    Res *f58;
} Rec;

typedef struct Obj {
    char pad_00[0x46];
    unsigned char state;
    char pad_47[0xD];
    Rec *rec;
} Obj;

extern int D_0021BD54;
extern void func_030128(Rec *r);
extern int func_030188(Rec *r, Obj *o);

static __inline__ int Rebase(int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021BD54 + *slot;
    return 1;
}

static __inline__ int ResolveLink(int *slot)
{
    int target;

    if (*slot == 0)
        return 0;
    target = D_0021BD54 + *slot;
    if (*(int *)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = target;
    return 1;
}

int func_165E30(Obj *o)
{
    Rec *rec = o->rec;

    if (!Rebase((int *)&rec->first))
        return 0;
    if (!ResolveLink((int *)&rec->second))
        return 0;
    if (!ResolveLink((int *)&rec->third))
        return 0;
    if (rec->f1C != 0)
        rec->f1C = D_0021BD54 + rec->f1C;
    ResolveLink((int *)&rec->f58);
    rec = (Rec *)((char *)rec + 0x20);
    func_030128(rec);
    if (!func_030188(rec, o))
        return 0;
    o->state = 0;
    return 1;
}
