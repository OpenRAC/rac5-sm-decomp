/* RAC5 role
 * Symbol: func_1BB440
 * Name: SpawnTwinMuzzleSparks
 * Kind: descriptive
 * Subsystem: Particles / Sparks
 * Confidence: medium
 * Behavior: Takes the object's stored local muzzle point and a second point
 *   0.292 beside it, transforms both to the world and emits one spark and one
 *   short flash at each. Every spark gets a random unit direction plus twice
 *   the backward direction of the object, and every flash a random size below
 *   0.2. Returns nothing.
 * Evidence: func_125E78 transforms the two points by the object matrix,
 *   rand, cosf and sqrtf build a uniform random direction, func_0DC240 starts
 *   the spark and func_0DC120 the viewer effect. The kind of object is not
 *   established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1BC8F0
 */

/* LEVEL_01.REL:0x1BC8F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    Vec3 muzzle;
} State;

typedef struct {
    float right[4];
    float up[4];
    Vec4 forward;
    Vec4 position;
    char pad40[0x18];
    State *state;
} Object;

extern void func_125E78(Vec4 *out, Object *object, Vec4 *point);
extern void func_0DC240(int group, Vec4 *position, Vec4 *direction, float speed, float length, float width, unsigned int color, unsigned int fade, float thin, float life, int mode, float scale, int style, int context);
extern void func_0DC120(int kind, Vec4 *position, unsigned int color, float scale, float amount, float time, int mode, int index, int mask, unsigned int flags);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomFloat(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Copy(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Flash(Vec4 *position, float scale)
{
    func_0DC120(0, position, 0xFFFFFFFF, scale, 0.0f, 0.017f, 0xFF, 7, 0, 0xFFFFFFFF);
}

void func_1BB440(Object *object)
{
    Vec4 first;
    Vec4 second;
    Vec4 offset;
    Vec4 direction;

    Copy(&first, &object->state->muzzle);
    first.w = 1.0f;
    Set(&offset, 0.292f, 0.0f, 0.0f, 0.0f);
    Add(&second, &first, &offset);
    func_125E78(&first, object, &first);
    func_125E78(&second, object, &second);
    RandomDirection(&direction);
    AddScaled(&direction, &object->forward, -2.0f);
    func_0DC240(1, &first, &direction, 0.036f, 0.5f, 0.01f, 0xFF2085E3, 0xFFFFFF, (0.003f * STEP * STEP), 0.3f, 0, 1.0f, 3, 0);
    Flash(&first, RandomFloat(0.0f, 0.2f));
    RandomDirection(&direction);
    AddScaled(&direction, &object->forward, -2.0f);
    func_0DC240(1, &second, &direction, 0.036f, 0.5f, 0.01f, 0xFF2085E3, 0xFFFFFF, (0.003f * STEP * STEP), 0.3f, 0, 1.0f, 3, 0);
    Flash(&second, RandomFloat(0.0f, 0.2f));
}
