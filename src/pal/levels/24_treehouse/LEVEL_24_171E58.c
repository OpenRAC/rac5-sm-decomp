/* RAC5 role
 * Symbol: func_171E58
 * Name: SpawnDebris
 * Kind: inferred
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Spawns the pooled model with key 0xB32180A3 at a position and
 *   returns it, or 0 when none is available. Its axes are built from the given
 *   direction and the up vector of the base matrix. The motion record gets the
 *   owner, a velocity along the direction, a small push against the base up
 *   vector, a random unit axis and a random spin between 6 and 12 degrees per
 *   step.
 * Evidence: The pool lookup reads the key table of D_001D7A10 and calls
 *   func_076C50; the axis is a random height with a random angle, and the spin
 *   range is 0.1047 to 0.2094 radians. The effect that uses it is not named by
 *   this code.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x173240
 */

/* LEVEL_24.REL:0x173240 */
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
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    int owner;
    Vec3 push;
    Vec3 axis;
    Vec3 velocity;
    float spin;
} Debris;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    Debris *debris;
} Object;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Pool;

extern Pool *D_001D7A10;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Object *func_076C50(Entry *entry, unsigned int key, Matrix *matrix, int flags);

static inline Entry *FindEntry(Pool *pool, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < pool->count; i++) {
        Entry *entry = &pool->entries[i];

        if (entry->key == key)
            return entry;
    }
    return 0;
}

static inline Object *Spawn(Pool *pool, unsigned int key, Matrix *matrix, int flags)
{
    Entry *entry = FindEntry(pool, key);

    if (entry == 0)
        return 0;
    return func_076C50(entry, key, matrix, flags);
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Scale(Vec3 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec4 *v)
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

static inline float RandomRange(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

static inline void RandomAxis(Vec3 *out)
{
    float angle;
    float c;
    float s;
    float across;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    across = Sqrt(1.0f - out->z * out->z);
    out->x = c * across;
    out->y = s * across;
}

Object *func_171E58(Matrix *base, int owner, const Vec3 *position, const Vec3 *direction, float speed)
{
    Object *object = Spawn(D_001D7A10, 0xB32180A3, 0, 0xFF);
    Debris *debris;

    if (object == 0)
        return 0;
    Copy(&object->matrix.forward, direction);
    object->matrix.forward.w = 0.0f;
    Cross(&object->matrix.right, &base->up, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    Normalize(&object->matrix.right);
    Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
    Copy(&object->matrix.position, position);
    object->matrix.right.w = 0.0f;
    object->matrix.up.w = 0.0f;
    object->matrix.forward.w = 0.0f;
    object->matrix.position.w = 1.0f;
    debris = object->debris;
    debris->spin = RandomRange((0.10471976548433304f * STEP), (0.20943953096866608f * STEP));
    debris->owner = owner;
    Scale(&debris->velocity, speed, direction);
    Scale(&debris->push, -(0.01111111231148243f * STEP * STEP), (const Vec3 *)&base->up);
    RandomAxis(&debris->axis);
    return object;
}
