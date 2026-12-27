/* RAC5 role
 * Symbol: func_1A53F0
 * Name: EmitSparkBurst
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: high
 * Behavior: Emits a burst of particles in front of an object. The center
 *   lies on the object, moved along its up vector and one unit toward the
 *   camera. From there it throws five orange sparks in random directions,
 *   three white flashes at the center and ten gray puffs of smoke that rise
 *   from a ring around it.
 * Evidence: The three loops call func_0DB010 with different colors, sizes
 *   and texture numbers. func_001200 returns the active camera, otherwise
 *   D_00230CC0 is used, and its front vector is negated. Reading the vector at
 *   0x10 as the up vector and the third group as smoke is inferred from the
 *   colors and the motion.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A6920
 */

/* LEVEL_03.REL:0x1A6920 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 front;
} Camera;

typedef struct {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
} Object;

extern Camera D_00230CC0;

extern Camera *func_001200(void);
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_0DB010(int kind, const Vec3 *pos, const Vec3 *velocity, float weight, float size, unsigned int color,
                        unsigned int end_color, float growth, float drag, float spin, void *parent, int mode, int texture);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float Random(float min, float max)
{
    float range = max - min;

    return Random01() * range + min;
}

static inline void Negate(Vec3 *o, const Vec3 *a)
{
    o->x = -a->x;
    o->y = -a->y;
    o->z = -a->z;
}

static inline void Copy(Vec3 *o, const Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void Add(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static inline void RandomDirection(Vec3 *o)
{
    float angle;
    float c;
    float s;
    float radius;

    o->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = Sqrt(1.0f - o->z * o->z);
    o->x = c * radius;
    o->y = s * radius;
}

static inline void RandomHeading(Vec3 *o)
{
    float angle = Random01() * 2.0f * 3.1415927f;

    o->x = cosf(angle);
    o->z = sinf(angle);
}

static inline void Spread(Vec3 *o, float radius)
{
    o->x *= radius;
    o->z *= radius;
}

static inline const Camera *GetCamera(void)
{
    return func_001200() ? func_001200() : &D_00230CC0;
}

void func_1A53F0(Object *o)
{
    Vec3 toward;
    Vec3 center;
    Vec3 velocity;
    Vec3 pos;
    unsigned int i;

    Negate(&toward, &GetCamera()->front);
    Copy(&center, &o->pos);
    Add(&center, &center, &o->up);
    Add(&center, &center, &toward);
    for (i = 0; i < 5; i++) {
        Vec3 offset;

        RandomDirection(&velocity);
        RandomHeading(&offset);
        Spread(&offset, 0.4f);
        offset.y = 0.0f;
        Add(&pos, &offset, &center);
        func_0DB010(0, &pos, &velocity, 0.0012f, 1.5f, 0xFF4080FF, 0, 1.0f, 0.0f, Random(-(0.10000001f * STEP), (0.10000001f * STEP)), 0, 1, 0x2C);
    }
    for (i = 0; i < 3; i++)
        func_0DB010(0, &center, &velocity, 0.0012f, 0.75f, 0xFFFFFFFF, 0, 1.0f, 0.0f, Random(-(0.10000001f * STEP), (0.10000001f * STEP)), 0, 1, 0x2C);
    for (i = 0; i < 10; i++) {
        Vec3 offset;

        RandomHeading(&velocity);
        Spread(&velocity, 0.0012f);
        velocity.y = Random(0.0f, (0.8000001f * STEP));
        RandomHeading(&offset);
        Spread(&offset, 0.4f);
        offset.y = 0.5f;
        Add(&pos, &offset, &center);
        func_0DB010(0, &pos, &velocity, (0.10000001f * STEP), 0.8f, 0xFF444444, 0xFFFFFF, 1.0f, 0.0f, Random(-(0.10000001f * STEP), (0.10000001f * STEP)), 0, 3, 0xE);
    }
}
