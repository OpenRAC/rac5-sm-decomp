/* RAC5 role
 * Symbol: func_19B3E0
 * Name: UpdateGlowingLeaf
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl07Leaf
 * Confidence: medium
 * Behavior: Per-frame update of a leaf that dissolves. It emits ten sparks
 *   around its body: each lies at a random distance along the forward vector,
 *   with a random sideways offset that shrinks toward the ends. It then lowers
 *   the gray tint of the body by 5; when the tint drops below zero it clears a
 *   flag bit of the body and removes the object through func_07E7F0.
 * Evidence: The class table names this slot Lvl07Leaf::update. func_0E6170
 *   receives a position, a velocity taken from D_0022CB88 and a color, like
 *   the spark wrapper at 0x0E1D48. The meaning of the cleared flag bit is not
 *   established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x19C848
 */

/* LEVEL_07.REL:0x19C848 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x5C - 0x40];
    union {
        unsigned int color;
        unsigned char red;
    } tint;
    char pad60;
    unsigned char flags;
} Body;

typedef struct {
    Body *body;
} LeafState;

typedef struct {
    char pad00[0x58];
    LeafState *state;
} Object;

extern Vec4 D_0022CB88;
extern int rand(void);
extern void func_0E6170(int first, Vec4 *position, Vec4 *velocity, float f0, float f1, float f2, float f3, float f4,
                        float f5, float f6, unsigned int color, int fifth, int sixth, float f7, int seventh, int eighth,
                        int ninth, unsigned int tenth);
extern void func_07E7F0(Object *object, int notify);

static __inline__ void Scale(Vec4 *out, const Vec4 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Blend(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float base, float range)
{
    return range * Random() + base;
}

static __inline__ float RandomBetween(float low, float high)
{
    return RandomRange(low, high - low);
}

static __inline__ void EmitSpark(Vec4 *position, Vec4 *velocity, unsigned int color, unsigned int tenth, float size)
{
    func_0E6170(0, position, velocity, 0.75f, 0.001f, size, size * 0.33333f, 0.0f, -0.012f, 1.0f, color, 1, 0x17, 0.0f,
                1, 0, 0, tenth);
}

void func_19B3E0(Object *object)
{
    Body *body;
    Vec4 position;
    Vec4 center;
    Vec4 velocity;
    float along;
    float side;
    float near;
    float far;
    unsigned int i;
    Vec4 *direction;
    int tint;

    body = object->state->body;
    Scale(&velocity, &D_0022CB88, 0.1f);
    AddScaled(&center, &body->position, &body->forward, -1.0f);
    direction = &velocity;
    for (i = 0; i < 10; i++) {
        along = RandomRange(-4.0f, 8.0f);
        near = 1.725f;
        far = 0.0f;
        side = Blend(&near, &far, Abs(along) * 0.25f);
        if (rand() >> 30)
            side = -side;
        side = RandomBetween(0.0f, side);
        AddScaled(&position, &center, &body->forward, along);
        AddScaled(&position, &position, &body->right, side);
        EmitSpark(&position, direction, 0xCC204080, 0xFFFFFFFF, RandomRange(8.3335f, (20.000397f / STEP)));
    }
    tint = body->tint.red;
    tint -= 5;
    if (tint < 0) {
        body->flags &= ~1;
        func_07E7F0(object, 1);
    }
    body->tint.color = (tint << 24) | (tint << 16) | (tint << 8) | tint;
}
