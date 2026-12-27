/* RAC5 role
 * Symbol: func_1D8388
 * Name: TickProximityCharge
 * Kind: descriptive
 * Subsystem: Actors / Explosives
 * Confidence: medium
 * Behavior: Counts the object's fuse down by one and does nothing more once
 *   it has gone off. For each member of the given group it adds 0.2 to that
 *   member's radius in the table and checks the horizontal distance to the
 *   charge; one member, recorded in the charge, is ignored while more than 840
 *   ticks remain. When a member is close enough, or the fuse reaches zero, it
 *   starts the effect, applies the area push, marks the object as spent and
 *   plays the sound D_00222724.
 * Evidence: The detonation calls func_0F6E68 with effect 4, func_1D5200 with
 *   radius 1.5 and strength 2.0, and func_083E30 with a sound descriptor.
 *   Which actor the recorded member is, and the unit of the fuse, are still
 *   unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1D9818
 */

/* LEVEL_04.REL:0x1D9818 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} V3;

typedef struct {
    Obj *object;
    int w4;
} Slot;

typedef struct {
    Slot slots[8];
    char pad40[4];
    unsigned char count;
} GroupRecord;

typedef struct {
    char pad00[0x58];
    GroupRecord *record;
} Group;

typedef struct {
    char pad00[8];
    Obj *owner;
    Obj *excluded_member;
} Charge;

typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} Sound;

typedef struct {
    char pad00[0x14];
    float radius;
} Tuning;

struct Obj {
    char pad00[0x30];
    V3 pos;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    Charge *charge;
    char pad5C[0x14];
    float timer;
};

extern Sound *D_00222724;

extern void func_0F6E68(unsigned int index, V3 *pos);
extern int func_1D5200(Obj *owner, Obj *excluded, V3 *center, Obj *source, float radius, float strength, float amount, V3 *direction);
extern void func_083E30(Obj *o, Sound *sound, int *handle, int loop, int a, int b, unsigned char priority, int c,
                        float f0, float f1, float f2, float f3);

static __inline__ void StartSound(Obj *o, Sound *sound, int *handle)
{
    if (sound != 0)
        func_083E30(o, sound, handle, 0, 0, 0, 0, 1, sound->a, sound->b, sound->c, sound->d);
}

static __inline__ void Detonate(Obj *o)
{
    func_0F6E68(4, &o->pos);
    func_1D5200(o->charge->owner, o, &o->pos, o, 1.5f, 2.0f, (0.33333334f * STEP), 0);
    o->state = 1;
    StartSound(o, D_00222724, 0);
}

static __inline__ float DistanceSquaredXZ(V3 *a, V3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void func_1D8388(Obj *o, Group *group, Tuning *tuning)
{
    Charge *charge;
    unsigned int count;
    unsigned int i;
    V3 *pos;

    count = group->record->count;
    o->timer -= 1.0f;
    if (o->state != 0)
        return;
    charge = o->charge;
    pos = &o->pos;
    for (i = 0; i < count; i++) {
        Obj *target = group->record->slots[i].object;
        float radius;

        if (target == charge->excluded_member && o->timer > 700.0f)
            continue;
        radius = tuning[i].radius + 0.2f;
        if (DistanceSquaredXZ(&target->pos, pos) <= radius * radius) {
            Detonate(o);
            return;
        }
    }
    if (o->timer <= 0.0f)
        Detonate(o);
}
