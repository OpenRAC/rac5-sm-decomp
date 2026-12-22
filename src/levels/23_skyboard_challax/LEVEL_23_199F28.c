/* RAC5 role
 * Symbol: func_199F28
 * Name: CollectSwarmTargets
 * Kind: inferred
 * Subsystem: Enemies / Swarm
 * Confidence: medium
 * Behavior: Builds a list of up to 32 targets within 15 units of a manager
 *   object: objects of the classes 0x804865E2 and 0x23823240 with a mode below
 *   3, then the entries returned by func_127598 with their positions. Targets
 *   that the manager already tracks in one of its five slots are removed from
 *   the list. The remaining ones are copied into the slots that are not locked
 *   and whose old target is no longer valid. It returns the number of new
 *   targets, or 0 when the manager is not active.
 * Evidence: It is called by the update function LEVEL_01:0x1B6528 of the
 *   class SwarmManager. func_127598 collects ids and positions of type-2
 *   entries within a squared radius of 225; an object target counts as lost
 *   when its flags contain one of the bits 0xE or its mode no longer fits its
 *   class.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x199F28; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x199F28 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Class;

typedef struct Obj Obj;

typedef struct {
    int kind;
    int id;
    Vec3 pos;
} Target;

typedef struct {
    int f00;
    Target targets[5];
    char pad68[0x14];
    int active;
    int f80;
    unsigned char locked[5];
} State;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    char pad44[1];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct {
    char pad00[0xC];
    Obj *objects;
    char pad10[0x14];
    unsigned int id;
    char pad28[8];
    int objectCount;
    char pad34[0x10];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

extern Registry *D_001DA190;

extern int func_127598(void);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001DA190->count; i++) {
        if (D_001DA190->entries[i].id == id)
            return &D_001DA190->entries[i];
    }
    return 0;
}

static inline float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static inline unsigned char IsSame(const Target *a, const Target *b)
{
    if (a->kind != b->kind)
        return 0;
    switch (a->kind) {
    case 0:
        return a->id == b->id;
    case 1:
        return a->id == b->id;
    }
    return 1;
}

static inline int IsLost(const Target *target)
{
    Obj *obj;

    switch (target->kind) {
    case 0:
        obj = (Obj *)target->id;
        return (obj->flags & 0xE) || (obj->class->id == 0x23823240 && obj->mode >= 3) || (obj->class->id == 0x804865E2 && obj->mode != 3);
    case 1:
        return 0;
    }
    return 1;
}

unsigned int func_199F28(Obj *self)
{
    State *state = self->state;
    Target list[32];
    int others[32];
    Vec3 positions[32];
    unsigned int count;
    unsigned int used;
    unsigned int i, slot;
    Entry *entry;

    if (state->active == 0)
        return 0;
    count = 0;
    entry = FindEntry(0x804865E2);
    if (entry) {
        Obj *obj;
        Obj *end;

        end = entry->objects + entry->objectCount;
        for (obj = entry->objects; obj != end; obj++) {
            if (DistanceSq(&obj->pos, &self->pos) < 225.0f && obj->mode < 3 && (self->flags & 0x40F) == 1) {
                list[count].kind = 0;
                list[count].id = (int)obj;
                count++;
                if (count == 32)
                    break;
            }
        }
    }
    if (count < 32) {
        entry = FindEntry(0x23823240);
        if (entry) {
            Obj *obj;
            Obj *end;

            end = entry->objects + entry->objectCount;
            for (obj = entry->objects; obj != end; obj++) {
                if (DistanceSq(&obj->pos, &self->pos) < 225.0f && obj->mode < 3 && (self->flags & 0x40F) == 1) {
                    list[count].kind = 0;
                    list[count].id = (int)obj;
                    count++;
                    if (count == 32)
                        break;
                }
            }
        }
        if (count < 32) {
            unsigned int k;
            unsigned int found = ((int (*)(int *out, Vec3 *outPos, int max, const Vec3 *pos, float radiusSq))func_127598)(others, positions, 32 - count, &self->pos, 225.0f);

            for (k = 0; k != found; k++) {
                list[count].kind = 1;
                list[count].id = others[k];
                list[count].pos = positions[k];
                count++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        unsigned int j;

        for (j = 0; j < 5; j++) {
            if (IsSame(&state->targets[j], &list[i])) {
                count--;
                list[i] = list[count];
                i--;
                break;
            }
        }
    }
    for (slot = 0, used = 0; slot < 5; slot++) {
        if (state->locked[slot] == 0 && IsLost(&state->targets[slot])) {
            if (used == count)
                break;
            state->targets[slot] = list[used++];
        }
    }
    return count;
}
