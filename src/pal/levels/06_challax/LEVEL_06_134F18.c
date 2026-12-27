/* RAC5 role
 * Symbol: func_134F18
 * Name: CreateSprayEffect
 * Kind: descriptive
 * Subsystem: Effects / Spawning
 * Confidence: medium
 * Behavior: Looks up class record 0x223A1CCE, creates an object from it and
 *   returns 0 when either step fails. The object frame gets the given front
 *   vector, a unit right vector (up vector of the source crossed with the
 *   front) and the matching up vector, and is placed at the given position.
 *   Its motion record gets a velocity along the front scaled by the last
 *   argument, an acceleration of -1/90 along the up vector of the source, a
 *   random unit axis and a random value between 6 and 12 degrees in radians.
 *   The new object is returned.
 * Evidence: func_076150 is the object creation call used with class records
 *   in other bodies. That the last two fields are a spin axis and a spin per
 *   frame, and that the first field is gravity, is inferred from their values.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1361F8
 */

/* LEVEL_06.REL:0x1361F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Entry {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct Table {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Source {
    Vec4 right;
    Vec4 up;
} Source;

typedef struct Motion {
    Vec3 gravity;
    Vec3 axis;
    Vec3 velocity;
    float spin;
} Motion;

typedef struct Effect {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    char pad40[0x18];
    Motion *motion;
} Effect;

extern Table *D_001F5990;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Effect *func_076150(Entry *entry, unsigned int id, void *matrix, int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return;
    length = Sqrt(squared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_001F5990;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static inline Effect *Create(unsigned int id)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_076150(entry, id, 0, 0xFF);
}

static inline void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void Multiply(Vec3 *out, const Vec3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

Effect *func_134F18(Source *source, Vec3 *position, Vec3 *front, float speed)
{
    Effect *effect = Create(0x223A1CCE);
    Motion *motion;

    if (effect == 0)
        return 0;
    motion = effect->motion;
    Copy(&effect->front, front);
    effect->front.w = 0.0f;
    Cross(&effect->right, &source->up, &effect->front);
    effect->right.w = 0.0f;
    Normalize(&effect->right);
    Cross(&effect->up, &effect->front, &effect->right);
    effect->up.w = 0.0f;
    Copy(&effect->position, position);
    effect->position.w = 1.0f;
    Scale(&motion->velocity, speed, front);
    Multiply(&motion->gravity, (Vec3 *)&source->up, -(0.01111111231148243f * STEP * STEP));
    RandomDirection(&motion->axis);
    motion->spin = RandomFloat((0.10471976548433304f * STEP), (0.20943953096866608f * STEP));
    return effect;
}
