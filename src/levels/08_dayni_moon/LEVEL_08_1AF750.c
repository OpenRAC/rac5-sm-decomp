/* RAC5 role
 * Symbol: func_1AF750
 * Name: DrawFlickeringGlow
 * Kind: descriptive
 * Subsystem: Effects / Glow
 * Confidence: high
 * Behavior: Draws a flickering glow a little in front of an object. Two
 *   quads are drawn at the same point for every active view, a larger one and
 *   a smaller one, each with a random size, a random mix of two colors and a
 *   random rotation.
 * Evidence: func_132158 mixes two colors, func_0A13C8 returns the context of
 *   a view, D_0023F334 is the mask of active views and func_0A3548 draws a
 *   rotated quad at a point. The texture number is taken from D_002E7040. The
 *   owner of the glow is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AF750; one complete USA placement
 */

/* LEVEL_08.REL:0x1AF750 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    char pad0C[0x30 - 0x0C];
    Vec3 position;
} Object;

typedef struct {
    char pad000[0x100];
    int glow;
} Textures;

typedef struct View View;

extern Textures D_002E7040;
extern struct {
    unsigned int mask;
} D_0023F334;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern View *func_0A13C8(unsigned int slot, int alternate);
extern void func_0A3548(const View *view, const Vec3 *point, int material, float width, float height, unsigned int color, float axisX,
                        float axisY, int depthBias);
extern unsigned int func_132158(unsigned int from, unsigned int to, float blend);

static inline float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return Random() * range + low;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void DrawQuad(const Vec3 *point, int material, float width, float height, unsigned int color, float axisX, float axisY,
                            int depthBias)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_0023F334.mask & (1 << i))
            func_0A3548(func_0A13C8(i, 0), point, material, width, height, color, axisX, axisY, depthBias);
    }
}

static inline void DrawRotatedQuad(const Vec3 *point, int material, float width, float height, unsigned int color, float angle,
                                   int depthBias)
{
    float cosine = cosf(angle);

    DrawQuad(point, material, width, height, color, cosine, SinFromCos(angle, cosine), depthBias);
}

void func_1AF750(Object *object)
{
    Vec3 point;

    AddScaled(&point, &object->position, &object->right, 0.3f);
    {
        int material = (D_002E7040.glow << 16) | 0x80007045;
        float size = RandomRange(0.4f, 0.6f);
        unsigned int color = func_132158(0xFF0099FF, 0xFF0050B0, Random());

        DrawRotatedQuad(&point, material, size, size, color, RandomRange(-3.1415927f, 3.1415927f), 400);
    }
    {
        int material = (D_002E7040.glow << 16) | 0x80007045;
        float size = RandomRange(0.2f, 0.5f);
        unsigned int color = func_132158(0xFF90F6FF, 0xFF30A6AF, Random());

        DrawRotatedQuad(&point, material, size, size, color, RandomRange(-3.1415927f, 3.1415927f), 400);
    }
}
