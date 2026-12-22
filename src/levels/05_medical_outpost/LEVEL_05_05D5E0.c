/* RAC5 role
 * Symbol: func_05D5E0
 * Name: PushNearbyObject
 * Kind: inferred
 * Subsystem: Objects / Hit reactions
 * Confidence: medium
 * Behavior: Searches for up to 16 objects around a point 0.75 above the
 *   given object, within the reach stored in D_00224C78. It skips the object
 *   held by the caller, the global player object and classes without a hit
 *   callback. For each remaining object it calls the hit callback with damage
 *   5 and the normalized direction from the point to that object, and returns
 *   1 as soon as a callback answers 2 or 3, otherwise 0.
 * Evidence: The callback slot at 0x20 of the class record is the same one
 *   that the accepted damage helpers call. The names held and player for the
 *   two skipped objects are guesses from how they are used.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x05D5E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x05D5E0 */
typedef struct { float x, y, z; } Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *self, int element, float damage, int hitClass, Vec3 *pos, Vec3 *dir, Object *source);
} ClassInfo;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    ClassInfo *cls;
    char pad44[0x59C - 0x44];
    Object *held;
};

typedef struct {
    char pad000[0x12C];
    float reach;
    char pad130[0x16C - 0x130];
    Object *player;
} World;

extern World D_00224C78;

extern float sqrtf(float x);
extern int func_01B980(Object **out, int max, Vec3 *pos, int a, int b, int c, int d, float radius);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale3(Vec3 *d, float s)
{
    d->x = d->x * s;
    d->y = d->y * s;
    d->z = d->z * s;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 2.3841858e-07f)) {
        float scale = 1.0f / sqrtf(len2);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

int func_05D5E0(Object *o)
{
    Object *hits[16];
    Vec3 from;
    Vec3 at;
    Vec3 dir;
    Object *hit;
    unsigned int i;
    unsigned int count;
    int result;

    Copy3(&from, &o->pos);
    from.y = from.y + 0.75f;
    count = func_01B980(hits, 16, &from, 0x129, 0x101, 0x36, 1, D_00224C78.reach);
    for (i = 0; i < count; i++) {
        hit = hits[i];
        if (hit == o->held)
            continue;
        if (hit == D_00224C78.player)
            continue;
        if (hit->cls->hit == 0)
            continue;
        Copy3(&at, &hit->pos);
        Sub3(&dir, &at, &from);
        Normalize3(&dir);
        result = hit->cls->hit(hit, 1, 5.0f, 1, &at, &dir, D_00224C78.player);
        if (result == 2 || result == 3)
            return 1;
    }
    return 0;
}
