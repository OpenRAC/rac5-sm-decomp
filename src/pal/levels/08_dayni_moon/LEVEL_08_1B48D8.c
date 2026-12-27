/* RAC5 role
 * Symbol: func_1B48D8
 * Name: LaunchArcProjectile
 * Kind: inferred
 * Subsystem: Boss / Projectile
 * Confidence: medium
 * Behavior: Spawns the pooled model with key 0xB54329D2 at the start point,
 *   stores the target point and computes a launch velocity that covers the
 *   distance in D_0026F9B8 divided by a difficulty factor, with a vertical
 *   part that compensates the fall. The model basis is then built from the
 *   velocity and D_00261B08, and an optional effect is attached.
 * Evidence: The pool lookup reads the key table of D_0024FC50 and calls
 *   func_0844E0, func_0274E8 returns a factor chosen by a small integer, and
 *   the vertical speed adds the flight time times 1/180. The owner of the
 *   projectile is not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B5D78
 */

/* LEVEL_08.REL:0x1B5D78 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned char pad00[0x24];
    int key;
    unsigned char pad28[0x44 - 0x28];
} PoolEntry;
typedef struct {
    unsigned char pad00[0x34];
    PoolEntry *entries;
    unsigned int count;
} Pool;
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 target;
    Vec3 velocity;
} Flight;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    unsigned char pad40[0x18];
    Flight *flight;
    unsigned char pad5C[0x14];
    float time;
} Projectile;

typedef struct {
    unsigned char pad00[0x14];
    float f[4];
} Info;

typedef struct {
    unsigned char pad00[0x14];
    Info *info;
} Effects;

extern Pool *D_0024FC50;
extern float D_00261A40[];
extern Vec3 D_00261B08;
extern float D_0026F9B8;
extern Effects D_003E7BA0;
extern float sqrtf(float);
extern Projectile *func_0844E0(PoolEntry *, int, float *, int);
extern float func_0274E8(void);
extern void func_088940(Projectile *, Info *, int, int, int, int, int, int, float, float, float, float);

static inline PoolEntry *FindEntry(Pool *pool, int key)
{
    unsigned int i;

    for (i = 0; i < pool->count; i++) {
        PoolEntry *entry = &pool->entries[i];

        if (entry->key == key)
            return entry;
    }
    return 0;
}

static inline Projectile *Spawn(Pool *pool, int key, float *matrix, int count)
{
    PoolEntry *entry = FindEntry(pool, key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, key, matrix, count);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.3841858e-07f)
        return;
    length = Sqrt(length);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void func_1B48D8(Vec3 *from, Vec3 *to)
{
    Vec3 delta;
    float time;
    float scale;
    Projectile *projectile;
    Flight *flight;
    Vec3 *velocity;

    projectile = Spawn(D_0024FC50, 0xB54329D2, D_00261A40, 0xFF);
    flight = projectile->flight;
    velocity = &flight->velocity;
    Copy(&flight->target, to);
    Copy((Vec3 *)&projectile->position, from);
    Sub(&delta, to, from);
    time = D_0026F9B8 / func_0274E8();
    velocity->y = delta.y / time + time * (0.005555556155741215f * STEP * STEP);
    scale = 1.0f / time;
    velocity->x = scale * delta.x;
    velocity->z = scale * delta.z;
    projectile->time = D_0026F9B8 / func_0274E8();
    Cross((Vec3 *)&projectile->right, &D_00261B08, velocity);
    Normalize((Vec3 *)&projectile->right);
    Copy((Vec3 *)&projectile->up, &D_00261B08);
    Cross((Vec3 *)&projectile->forward, (Vec3 *)&projectile->right, &D_00261B08);
    if (D_003E7BA0.info != 0)
        func_088940(projectile, D_003E7BA0.info, 0, 0, 0, 0, 0, 1, D_003E7BA0.info->f[0], D_003E7BA0.info->f[1], D_003E7BA0.info->f[2], D_003E7BA0.info->f[3]);
}
