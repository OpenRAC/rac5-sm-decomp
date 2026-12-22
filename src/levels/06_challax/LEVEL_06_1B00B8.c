/* RAC5 role
 * Symbol: func_1B00B8
 * Name: FindNearestAcceptedObject
 * Kind: descriptive
 * Subsystem: World objects / Search
 * Confidence: medium
 * Behavior: Returns 0 when the controller is disabled and returns its forced
 *   object when one is set. Otherwise scans the world object array for flagged
 *   objects whose type kind is in a two-entry table, that lie inside the
 *   controller zone and pass the table entry test, and returns the one nearest
 *   in the XZ plane. Writes the best squared distance through the optional
 *   output pointer and the matching table index into byte 0x60 of the state
 *   block.
 * Evidence: D_00216498 supplies the kind and the accept function,
 *   func_07D818 tests the object position against the zone, and D_001F5990
 *   holds the object array and count. The meaning of the two kinds is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1B00B8; one complete USA placement
 */

/* LEVEL_06.REL:0x1B00B8 */
struct TriggerVolume;

typedef struct ObjType {
    char pad_00[0x24];
    int kind;
} ObjType;

typedef struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    ObjType *type;
    char pad_44[0x20];
    unsigned int flags;
    char pad_68[0x18];
} Obj;

typedef struct World {
    char pad_00[0x44];
    Obj *objs;
    unsigned int count;
} World;

typedef struct TypeEntry {
    char pad_00[4];
    int (*accept)(Obj *);
    char pad_08[0xC];
    int kind;
    char pad_18[4];
} TypeEntry;

typedef struct Ctrl {
    char pad_00[0x14];
    const struct TriggerVolume *zone;
    char pad_18[0x18];
    Obj *forced;
    char pad_34[0x18];
    unsigned char enabled;
} Ctrl;

typedef struct Self {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x18];
    Ctrl *ctrl;
    char *state;
} Self;

extern World *D_001F5990;
extern TypeEntry D_00216498[];

extern int func_07D818(const struct TriggerVolume *volume, const float *point);

static __inline__ float DistSqXZ(float *a, float *b)
{
    float d[3];

    d[0] = a[0] - b[0];
    d[2] = a[2] - b[2];
    return d[0] * d[0] + d[2] * d[2];
}

Obj *func_1B00B8(Self *self, float *outDist)
{
    Ctrl *ctrl;
    char *state;
    Obj *best;
    Obj *o;
    TypeEntry *entry;
    unsigned char bestKind;
    unsigned int i;
    unsigned int j;
    float bestDist;
    float dist;

    state = self->state;
    ctrl = self->ctrl;
    if (ctrl->enabled == 0)
        return 0;
    if (ctrl->forced != 0)
        return ctrl->forced;
    bestKind = 0;
    best = 0;
    bestDist = 10000.0f;
    for (i = 0; i < D_001F5990->count; i++) {
        o = &D_001F5990->objs[i];
        if ((o->flags & 1) == 0)
            continue;
        for (j = 0; j < 2; j++) {
            if (o->type->kind == D_00216498[j].kind)
                break;
        }
        if (j == 2)
            continue;
        if (!func_07D818(ctrl->zone, o->pos))
            continue;
        entry = &D_00216498[j];
        if (!entry->accept(o))
            continue;
        dist = DistSqXZ(o->pos, self->pos);
        if (dist < bestDist) {
            best = o;
            bestDist = dist;
            bestKind = j;
        }
    }
    if (outDist != 0)
        *outDist = bestDist;
    state[0x60] = bestKind;
    return best;
}
