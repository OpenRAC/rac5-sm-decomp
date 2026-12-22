/* RAC5 role
 * Symbol: func_180668
 * Name: ActivateElevatorRings
 * Kind: descriptive
 * Subsystem: Moby / ElevatorRings
 * Confidence: high
 * Behavior: Turns the record's two stored offsets into addresses and returns
 *   0 when either is missing. Stores the difference of two values of the
 *   second target's data divided by the record's count, and returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of ElevatorRings. The first
 *   offset is cleared when its target's word at +0x40 is zero. The stored
 *   result divides the range from +0x04 to +0x14 by the record's count, which
 *   suits an even spacing of the rings.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x180668; one complete USA placement
 */

/* LEVEL_02.REL:0x180668 */
extern int D_0021BD54;

typedef struct Info {
    char pad00[4];
    float f04;
    char pad08[0xC];
    float f14;
} Info;

typedef struct Ent {
    char pad00[4];
    Info *info;
} Ent;

typedef struct Rec {
    int link;
    Ent *ent;
    unsigned int count;
} Rec;

typedef struct Obj {
    char pad00[0x54];
    Rec *rec;
    float *out;
} Obj;

static __inline__ int ResolveLink(Rec *r)
{
    int target;

    if (r->link == 0)
        return 0;
    target = D_0021BD54 + r->link;
    if (*(int *)(target + 0x40) == 0) {
        r->link = 0;
        return 0;
    }
    r->link = target;
    return 1;
}

static __inline__ int ResolveEnt(Rec *r)
{
    int off = (int)r->ent;
    int ok;

    if (off == 0) {
        ok = 0;
    } else {
        r->ent = (Ent *)(D_0021BD54 + off);
        ok = 1;
    }
    return ok;
}

int func_180668(Obj *o)
{
    Rec *r = o->rec;
    Info *info;

    if (!ResolveLink(r))
        return 0;
    if (!ResolveEnt(r))
        return 0;
    info = r->ent->info;
    *o->out = (info->f14 - info->f04) / (float)r->count;
    return 1;
}
