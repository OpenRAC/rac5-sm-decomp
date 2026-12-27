/* RAC5 role
 * Symbol: func_1F76C8
 * Name: SpawnBurstEffect
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Plays the burst effect of an object. It triggers effect 0 at the
 *   object's position, emits seven particles at random points half a unit
 *   around it that drift along the object's forward axis with a small random
 *   part, and five more at rest closer to the center. Then it stops the effect
 *   stored in the object's data when there is one and plays the sound of the
 *   effect on the object.
 * Evidence: func_0EFC18 is the particle call also used by LEVEL_06:1832D0
 *   with the same argument layout; the random unit vectors are built from
 *   rand, cosf and sqrtf. func_088AA8 takes a stored effect or sound record
 *   and func_088940 plays the sound D_00252780 with its volume, pitch and
 *   distances. Which class owns the function and the meaning of effect 0 in
 *   func_0FB378 are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1F8BF0
 */

/* LEVEL_08.REL:0x1F8BF0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x18];
    void *effect;
} Data;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x54 - 0x40];
    Data *data;
} Object;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

extern Sound *D_00252780;
extern Vec3 D_00261AF8;
extern float D_003EAC88;

extern float cosf(float angle);
extern int rand(void);
extern float sqrtf(float x);
extern void func_088940(Object *object, Sound *sound, int a2, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float distance, float falloff);
extern void func_088AA8(void *effect);
extern void func_0EFC18(int blend, const Vec3 *position, const Vec3 *velocity, float size, float growth, float width, float height,
                        float opacity, float spin, unsigned int color, float gravity, int kind, int texture, float delay, int a8, int a9,
                        int a10, unsigned int end_color);
extern void func_0FB378(int kind, const Vec3 *position);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SinFromCos(float cosine, float angle)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomAxis(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = SinFromCos(cosine, angle);
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(Vec3 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

void func_1F76C8(Object *object)
{
    Vec3 position;
    Vec3 velocity;
    unsigned int i;
    unsigned int j;

    func_0FB378(0, (Vec3 *)&object->position);
    for (i = 0; i < 7; i++) {
        unsigned int end_color;

        RandomAxis(&position);
        Scale(&position, 0.5f);
        Add(&position, (Vec3 *)&object->position);
        RandomAxis(&velocity);
        Scale(&velocity, 0.1f);
        Add(&velocity, (Vec3 *)&object->forward);
        Scale(&velocity, (0.20000001788139343f * STEP));
        end_color = 0xFFFFFFFF;
        func_0EFC18(0, &position, &velocity, RandomRange(0.1f, 0.3f), (0.001f * STEP * STEP), 50.00099563598633f, 41.667496f, RandomRange((0.5f * STEP), (0.5f * STEP)),
                    RandomRange(0.0f, 0.0f), 0xFF4080FF, D_003EAC88, 1, 14, 0.0f, 0, 0, 0, end_color);
    }
    for (j = 0; j < 5; j++) {
        unsigned int end_color;

        RandomAxis(&position);
        Scale(&position, 0.2f);
        Add(&position, (Vec3 *)&object->position);
        Copy(&velocity, &D_00261AF8);
        end_color = 0xFFFFFFFF;
        func_0EFC18(1, &position, &velocity, RandomRange(0.1f, 0.3f), 0.0f, 16.667f, 8.3335f, RandomRange((0.5f * STEP), (0.5f * STEP)),
                    RandomRange((0.05000000447034836f * STEP), 0.023999996f), 0xFF4080FF, 0.0f, 1, 14, 0.0f, 0, 0, 0, end_color);
    }
    if (object->data->effect != 0)
        func_088AA8(object->data->effect);
    if (D_00252780 != 0)
        func_088940(object, D_00252780, 0, 0, 0, 0, 0, 1, D_00252780->volume, D_00252780->pitch, D_00252780->distance, D_00252780->falloff);
}
