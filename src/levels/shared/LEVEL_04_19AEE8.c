/* RAC5 role
 * Symbol: func_19AEE8
 * Name: FindNearestTarget
 * Kind: inferred
 * Subsystem: Level 04 / Targeting
 * Confidence: medium
 * Behavior: Searches up to 24 entities in the owner's list and returns the
 *   best one, or 0 when the owner's state is 3 to 6 or none qualifies. Each
 *   entity must pass its own check method. Its horizontal distance, increased
 *   by a radius unless its class key is 0x66B80B74, must be the smallest so
 *   far or within range for a first pick, and the cosine to the source
 *   direction must reach the given minimum.
 * Evidence: The entity's method table is called at offset 8 before any test;
 *   the horizontal offset is normalised with sqrtf and compared with the
 *   source direction. The class behind key 0x66B80B74 and the meaning of the
 *   owner state are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19AEE8, LEVEL_08.REL + 0x1BBC18; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x19AEE8 */
typedef struct Ent Ent;
typedef struct Sub Sub;

typedef struct {
    char pad00[0x24];
    int key;
} Cls;

typedef struct {
    int w00;
    int w04;
    int (*check)(Ent *ent, Sub *sub);
} Methods;

struct Sub {
    Methods *methods;
};

struct Ent {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Cls *cls;
    char pad44[0x58 - 0x44];
    Sub *sub;
};

typedef struct {
    Ent *items[24];
    char pad60;
    unsigned char count;
} List;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x58 - 0x46];
    List *list;
} Owner;

typedef struct {
    char pad00[0x20];
    float dir[3];
    char pad2C[4];
    float pos[3];
} Source;

extern float sqrtf(float x);

static __inline__ void FlatDelta(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[2] - b[2];
}

static __inline__ float FlatDot(float *v, float *dir)
{
    return v[0] * dir[0] + v[1] * dir[2];
}

static __inline__ float SetLength(float *v, float size)
{
    float d2 = v[0] * v[0] + v[1] * v[1];
    float len;

    if (d2 < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(d2);
    d2 = size / len;
    v[0] = d2 * v[0];
    v[1] = d2 * v[1];
    return len;
}

static __inline__ float *Larger(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float Max(float a, float b)
{
    return *Larger(&a, &b);
}

Ent *func_19AEE8(Owner *o, Source *source, float range, float minDot, float radius)
{
    List *list;
    Ent *ent;
    Ent *best;
    unsigned char i;
    float delta[2];
    float len;
    float dist;
    float nearest;
    int other;

    if ((unsigned int)(o->state - 3) < 4)
        return 0;
    list = o->list;
    nearest = range;
    best = 0;
    for (i = 0; i < list->count; i++) {
        ent = list->items[i];
        if (ent->sub->methods->check(ent, ent->sub)) {
            FlatDelta(delta, ent->pos, source->pos);
            other = ent->cls->key != 0x66B80B74;
            len = SetLength(delta, 1.0f);
            dist = len + (float)other * radius;
            if (dist <= nearest || (other && best == 0 && dist <= range + radius)) {
                if (minDot <= Max(FlatDot(delta, source->dir), -1.0f)) {
                    best = ent;
                    nearest = dist;
                }
            }
        }
    }
    return best;
}
