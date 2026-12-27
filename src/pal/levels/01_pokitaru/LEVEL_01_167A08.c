/* RAC5 role
 * Symbol: func_167A08
 * Name: SpawnDoubleBursts
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Spawns two bursts of three effects each. Every effect starts at
 *   a random point on a sphere of radius 0.08 around the position of the
 *   emitter, with random speed, size, decay and spin, and is submitted twice
 *   with func_0DB228, first in a coloured and then in a smaller white form.
 *   The second burst starts 7.054 units beside the first one along the x axis.
 *   Speed, decay and spin use a 1/25 step. The period keeps its 1/30 step.
 * Evidence: The points are built from a random height and a random angle
 *   with cosf and sqrtf, and all values use rand scaled to a range. The only
 *   caller lies behind DropshipB::update in the module and is not yet
 *   decompiled, so the use as an engine or muzzle effect is not known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x168D48
 */

/* LEVEL_01.REL:0x168D48 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x90];
    Vec4 position;
} Emitter;

typedef struct {
    char pad_00[0x54];
    Emitter *emitter;
} Object;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0DB228(int kind, const Vec4 *position, const Vec4 *direction, float speed, float size, unsigned int start, unsigned int end, float period, float decay, float angle, const void *matrix, int count, int texture);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * 4.656612873077393e-10f * limit;
}

static __inline__ float RandomRange(float low, float high)
{
    return low + RandomUpTo(high - low);
}

static __inline__ float RandomAround(float center, float spread)
{
    return RandomRange(center - spread, center + spread);
}

static __inline__ float PerSecond(float value, float step)
{
    return value * 0.5f * step * 60.0f;
}

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle, cosine, sine, radial;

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

static __inline__ void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(Vec4 *v, const Vec4 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void SpawnDouble(const Vec4 *position, const Vec4 *direction, float speed, float size, float period, float decay, float angle, const void *matrix, int count, int texture)
{
    func_0DB228(3, position, direction, speed, size, 0xFF204080, 0x204080, period, decay, angle, matrix, count, texture);
    func_0DB228(2, position, direction, speed, size * 0.5f, 0xFFFFFFFF, 0xFFFFFFFF, period, decay, angle, matrix, count, texture);
}

static __inline__ void Burst(Object *object, Emitter *emitter, int second)
{
    Vec4 position;
    Vec4 beside;
    Vec4 direction;
    float speed, size, decay, angle;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        position.w = 1.0f;
        RandomDirection(&position);
        Scale(&position, 0.08f);
        Add(&position, &emitter->position);
        Copy(&beside, &position);
        beside.x += 7.054f;
        Set(&direction, 0.0f, 0.0f, -1.0f);
        direction.w = 0.0f;
        speed = RandomAround(PerSecond(0.2f, 1.0f / 25.0f), PerSecond(0.0f, 1.0f / 25.0f));
        size = RandomAround(0.7f, 0.03f);
        decay = RandomAround(PerSecond(0.07f, 1.0f / 25.0f), PerSecond(0.001f, 1.0f / 25.0f));
        angle = RandomAround(PerSecond(0.1f, 1.0f / 25.0f), PerSecond(0.1f, 1.0f / 25.0f));
        SpawnDouble(second ? &beside : &position, &direction, speed, size, PerSecond(0.25f, 1.0f / 30.0f), decay, angle, object, 1, 5);
    }
}

void func_167A08(Object *object)
{
    Emitter *emitter = object->emitter;

    Burst(object, emitter, 0);
    Burst(object, emitter, 1);
}
