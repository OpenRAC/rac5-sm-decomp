/* RAC5 role
 * Symbol: func_1B8148
 * Name: SpawnScatteredSpark
 * Kind: inferred
 * Subsystem: Weapons / Projectiles
 * Confidence: medium
 * Behavior: Creates a spark actor at a position, flying in a given
 *   direction. When the last argument is zero, half of the calls bend the
 *   direction: they add 3 units spread at a random angle over the up axis of
 *   the owner's frame and the side axis to 10 units of the direction, always
 *   upward, and normalise the result. If that vector is too short, the plain
 *   direction is used. The new actor gets the value at offset 0x3C of gadget
 *   record 0xF, and its state is linked to the owner.
 * Evidence: The accepted func_1B87D0 builds the spark actor from position,
 *   direction and three parameters. The accepted func_024BF0 returns a gadget
 *   record from a slot and a level. func_03B940 returns the frame stored in
 *   the owner.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B8148; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1B8148 */
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 dir;
    float w2;
} Basis;

typedef struct {
    char pad00[0xF8];
    int level;
} Owner;

typedef struct {
    Owner *owner;
} Work;

typedef struct {
    char pad00[0x58];
    Work *work;
} Actor;

typedef struct {
    char pad00[0x3C];
    int damage;
} Gadget;

extern int func_024BF0(int slot, int y);
extern char *func_03B940(char *object);
extern Actor *func_1B87D0(float a, Vec3 *pos, Vec3 *dir, int p4, int p5);

static __inline__ void Scale3(Vec3 *d, Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void ScaleBy(Vec3 *d, float k)
{
    d->x *= k;
    d->y *= k;
    d->z *= k;
}

static __inline__ void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void NormOr(Vec3 *d, Vec3 *a, Vec3 *other)
{
    float l;

    l = a->x * a->x + a->y * a->y + a->z * a->z;
    if (l < 2.3841858e-07f) {
        d->x = other->x;
        d->y = other->y;
        d->z = other->z;
        return;
    }
    Scale3(d, a, 1.0f / sqrtf(l));
}

void func_1B8148(Actor *o, Vec3 *pos, Vec3 *dir, int aimed)
{
    Work *w = o->work;
    Owner *owner = w->owner;
    Gadget *g;
    Actor *spark;
    Basis *m;
    Vec3 *up;
    Vec3 d;
    Vec2 c;
    Vec3 a;
    Vec3 b;
    float ang;

    g = (Gadget *)func_024BF0(0xF, owner->level);
    if (aimed == 0 && (rand() >> 30) != 0) {
        m = (Basis *)func_03B940((char *)w->owner);
        ang = (float)rand() * 4.6566129e-10f * 2.0f * 3.1415927f;
        c.x = cosf(ang);
        c.y = sinf(ang);
        if (c.x < 0.0f) {
            c.x = -c.x;
        }
        up = &m->up;
        Scale3(&a, up, c.x * 3.0f);
        Cross(&b, dir, up);
        ScaleBy(&b, 3.0f * c.y);
        Scale3(&d, dir, 10.0f);
        Add3(&d, &d, &a);
        Add3(&d, &d, &b);
        NormOr(&d, &d, dir);
    } else {
        d.x = dir->x;
        d.y = dir->y;
        d.z = dir->z;
    }
    spark = func_1B87D0(0.80000007f, pos, &d, g->damage, aimed);
    if (spark != 0) {
        spark->work->owner = owner;
    }
}
