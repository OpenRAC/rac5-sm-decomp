/* RAC5 role
 * Symbol: func_137D28
 * Name: SpawnAcidHitEffect
 * Kind: descriptive
 * Subsystem: Weapons / Acid bomb
 * Confidence: high
 * Behavior: Effect of an acid hit on an actor when the effect flag of the
 *   bomb is set. It shows a flash a quarter of the way from the bomb to the
 *   actor in a color that depends on the weapon level. For the first hit of a
 *   frame it also emits fifteen trails and two groups of ten drops from the
 *   bomb: their directions are the right axis of the actor turned around the
 *   line to it, spread evenly with a small random part and thrown slightly
 *   upward. Some drops get the bomb as owner and a different update function.
 * Evidence: LEVEL_01_136740 is Acidbomb::update and uses the same record
 *   with the start vector at 0x30 and the level at 0x48; the tables at
 *   D_0021AEB8 follow its tables. func_0E4C48, func_0DC240 and func_0E3820
 *   emit line, trail and drop particles. What the update function func_1373F8
 *   does with the owner is not read here.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x138FF8
 */

/* LEVEL_01.REL:0x138FF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix frame;
} Actor;

typedef struct {
    char pad00[0x30];
    Vec4 start;
    int word_40;
    float trail;
    unsigned int level;
    int word_4C;
    int kind;
    void *voice;
    int flags;
} Data;

typedef struct {
    Matrix frame;
    char pad40[0x58 - 0x40];
    Data *data;
} Object;

typedef struct {
    int word_00;
    Actor *actor;
    int slot;
} Hit;

typedef union {
    struct {
        Matrix rotation;
        Vec4 heading;
    } trail;
    struct {
        Vec4 start;
        Matrix rotation;
        Vec4 velocity;
    } drop;
} Work;

typedef struct Drop Drop;

struct Drop {
    void (*update)(Drop *drop);
    char pad04[0x5C - 0x4];
    Object *owner;
};

extern Vec3 D_00217E78;
extern const unsigned int D_0021AEB8[2];
extern const unsigned int D_0021AEC0[2];
extern const unsigned int D_0021AED8[2];
extern const unsigned int D_0021AEF0[2][10];
extern const int D_0021AF40[10];
extern const int D_0021AF68[10];
extern const int D_0021AF90[10];

extern int rand(void);
extern float sqrtf(float x);
extern void func_123CB8(Matrix *matrix, float x, float y, float z, float angle);
extern void func_126100(Vec4 *out, const Matrix *matrix, const Vec4 *vector);
extern void func_1373F8(Drop *drop);
extern void func_0E4C48(int blend, const Vec4 *start, const Vec3 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin,
                        unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, int tint);
extern void func_0DC240(int group, const Vec4 *origin, const Vec4 *direction, float speed, float distance, float width, unsigned int color,
                        unsigned int end_color, float shrink, float lifetime, int mode, float scale, int style, int flag);
extern Drop *func_0E3820(int list, const Vec4 *position, const Vec4 *velocity, float size, float gravity, float speed, float lifetime, float angle, float drag, unsigned int color, float scale, int blend, int texture, int layer, int sorted, int frame, int flags);

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return;
    Scale(v, length / sqrtf(square));
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float RandomScaled(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range;
}

static __inline__ float RandomSpread(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range - range * 0.5f;
}

static __inline__ void Scatter(Vec4 *out, const Vec4 *center)
{
    out->x = center->x + RandomRange(-0.6000000238418579f, 1.2000000476837158f);
    out->y = center->y + RandomRange(-0.6000000238418579f, 1.2000000476837158f);
    out->z = center->z + RandomRange(-0.6000000238418579f, 1.2000000476837158f);
}

static __inline__ void Follow(Drop *drop, Object *owner)
{
    drop->owner = owner;
    drop->update = func_1373F8;
}

static __inline__ void Flash(const Vec4 *position, unsigned int color, int mask)
{
    func_0E4C48(1, position, &D_00217E78, 0.5f, 0.0f, 16.667f, 6.2501245f, 0.072f, (0.20000001788139343f * STEP),
                color, 0.0f, 3, 0x18, 0.0f, 1, 0, 0, mask);
}

void func_137D28(Object *object, const Hit *hit)
{
    Data *data = object->data;
    Vec4 *center;
    Actor *actor;
    int upgraded;
    Vec4 direction;
    Vec4 position;
    Work work;
    float angle;
    float side;
    float step;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (!(data->flags & 1))
        return;
    actor = hit->actor;
    center = &data->start;
    upgraded = data->level >= 3;
    Subtract(&direction, &actor->frame.position, center);
    Scale(&direction, 0.25f);
    Add(&position, center, &direction);
    SetLength(&direction, 1.0f);
    Flash(&position, D_0021AEB8[upgraded], 1 << hit->slot);
    if (hit->slot != 0)
        return;
    for (i = 0; i < 15; i++) {
        func_123CB8(&work.trail.rotation, direction.x, direction.y, direction.z, RandomScaled(6.2831854820251465f));
        func_126100(&work.trail.heading, &work.trail.rotation, &actor->frame.right);
        func_0DC240(0, center, &work.trail.heading, 0.288f, 1.0f, 0.20000000298023224f, D_0021AEC0[upgraded], 0xA0FFA0,
                    0.004000000189989805f, (2.0f * STEP), 0, 1.0f, 3, 0);
    }
    side = 1.0f;
    angle = 0.0f;
    step = 0.3141592741012573f;
    for (j = 0; j < 10; j++) {
        Drop *drop;

        Scatter(&work.drop.start, center);
        func_123CB8(&work.drop.rotation, direction.x, direction.y, direction.z, angle + RandomSpread(0.1745329350233078f));
        angle -= step;
        func_126100(&work.drop.velocity, &work.drop.rotation, &actor->frame.right);
        Scale(&work.drop.velocity, (0.10000000894069672f * STEP));
        work.drop.velocity.y += 0.108f;
        drop = func_0E3820(0, &work.drop.start, &work.drop.velocity, 0.15000000596046448f, (0.009999999776482582f * STEP * STEP), 66.668f, (5.0000996589660645f / STEP), side * 0.036f, 0.036f, D_0021AED8[upgraded], 1.0f, 1, 8, 1, 0, 0, 0);
        side = -side;
        if (j == 0 || j == 9) {
            if (drop != 0)
                Follow(drop, object);
        }
    }
    angle = 0.0f;
    for (k = 0; k < 10; k++) {
        Drop *drop;

        Scatter(&work.drop.start, center);
        func_123CB8(&work.drop.rotation, direction.x, direction.y, direction.z, angle + RandomSpread(0.1745329350233078f));
        func_126100(&work.drop.velocity, &work.drop.rotation, &actor->frame.right);
        Scale(&work.drop.velocity, 0.048f);
        work.drop.velocity.y += 0.096f;
        drop = func_0E3820(D_0021AF90[k], &work.drop.start, &work.drop.velocity, 0.5f, (0.009999999776482582f * STEP * STEP), 66.668f, (5.0000996589660645f / STEP), side * 0.036f, 0.036f, D_0021AEF0[upgraded][k], 1.0f, D_0021AF68[k], D_0021AF40[k], 0, 0, 0, 0);
        if (drop != 0 && k != 4 && k != 6)
            Follow(drop, object);
        angle -= step;
        side = -side;
    }
}
