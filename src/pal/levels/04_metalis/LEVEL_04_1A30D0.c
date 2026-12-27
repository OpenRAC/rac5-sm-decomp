/* RAC5 role
 * Symbol: func_1A30D0
 * Name: UpdateFlameBatches
 * Kind: descriptive
 * Subsystem: Effects / Flames
 * Confidence: medium
 * Behavior: Callback that runs over a circular list of flame batches. For
 *   every flame of a batch it hits the objects within one unit of the flame,
 *   brings the flame points into world space when the flame hangs on an
 *   object, and emits one short spark that rises along the up vector for seven
 *   to nine frames. In one of five cases it also emits two larger puffs of
 *   random size and life, the second one slightly displaced.
 * Evidence: LEVEL_01:0x197B58 registers this function as a callback.
 *   func_1A2EB0 applies an attack record around a point, func_0EA508 creates
 *   the sprites with a color, a texture and a life, and func_131FC0 rotates
 *   vectors by the parent object. That the points are flames is inferred from
 *   the orange sparks, the smoke colors and the attack.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1A4530
 */

/* LEVEL_04.REL:0x1A4530 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec3 position;
} Object;

typedef struct {
    char pad00[0x10];
    Vec3 points[3];
    Object *parent;
    char pad38[0x10];
} Flame;

typedef struct Batch {
    char pad00[4];
    struct Batch *next;
    Flame *flames;
    unsigned short first;
    unsigned short count;
} Batch;

extern Vec3 D_00231808;

extern int rand(void);
extern void func_0EA508(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, int a, int b, int c, unsigned int tint);
extern void func_131FC0(Vec3 *out, Object *matrix, Vec3 *in, int count);
extern void func_1A2EB0(Vec3 *center, float radius);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + RandomUnit() * range;
}

static __inline__ int RandomIndex(int count)
{
    if (count != 0)
        return rand() % count;
    return 0;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyPoint(Vec4 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec4 *d, float k, const Vec3 *s)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ Vec4 Jitter(const Vec4 *p, float range)
{
    Vec4 out = {0};

    out.x = p->x + RandomFloat(-range, range);
    out.y = p->y + RandomFloat(-range, range);
    out.z = p->z + RandomFloat(-range, range);
    return out;
}

static __inline__ void AddPuff(int blend, const Vec4 *position, const Vec4 *velocity, float size, float life, float fade, float turn, float spin, unsigned int color, int layer, int texture)
{
    func_0EA508(blend, position, velocity, size, 0.0f, life, fade, turn, spin, color, 1.0f, layer, texture, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_1A30D0(Batch *list)
{
    Batch *batch;
    Flame *flame;
    Flame *last;

    for (batch = list->next; batch != list; batch = batch->next) {
        flame = batch->flames + batch->first;
        last = flame + batch->count;
        do {
            Vec3 points[3];
            Vec4 position;
            Vec4 velocity;
            Vec4 puff;
            const Vec4 *at;
            const Vec4 *drift;
            Object *parent;
            float speed;
            float size;
            int life;
            unsigned int extra;

            func_1A2EB0(&flame->points[0], 1.0f);
            parent = flame->parent;
            if (parent != 0) {
                func_131FC0(points, parent, flame->points, 3);
                Add(&points[0], &points[0], &parent->position);
            } else {
                Copy(&points[0], &flame->points[0]);
                Copy(&points[1], &flame->points[1]);
                Copy(&points[2], &flame->points[2]);
            }
            CopyPoint(&position, &points[0]);
            position.w = 1.0f;
            speed = RandomFloat(0.032f, 0.064f);
            life = 5 + RandomIndex(3);
            size = RandomFloat(0.05f, 0.15f);
            Scale(&velocity, speed, &D_00231808);
            at = &position;
            drift = &velocity;
            AddPuff(0, at, drift, 0.15f, (float)life, life * 0.5f, -(0.10000001f * STEP), -0.024f, 0xFF4080FF, 1, 0x17);
            if (RandomIndex(5) == 0) {
                AddPuff(2, at, drift, size, (float)(life + (extra = RandomIndex(life))), life * 0.66600001f, -(0.10000001f * STEP), 0.012f, 0xFF808080, 3, 0);
                puff = Jitter(&position, 0.05f);
                AddPuff(1, &puff, drift, size, (float)(life + extra), life * 0.66600001f, (0.050000004f * STEP), 0.012f, 0x80808080, 1, 0);
            }
        } while (++flame != last);
    }
}
