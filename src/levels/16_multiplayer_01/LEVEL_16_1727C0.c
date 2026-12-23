/* RAC5 role
 * Symbol: func_1727C0
 * Name: DrawTurretShotGlow
 * Kind: inferred
 * Subsystem: Effects / Glow sprites
 * Confidence: medium
 * Behavior: Draws three glow sprites in a row along the forward axis of an
 *   object, each with a random size between one and two times the object scale
 *   and a random rotation. Before drawing it sets the channel mask to all
 *   ones.
 * Evidence: func_08B9F8 receives the position, the texture word D_001BE2CC,
 *   the color, the sizes and the cosine and sine of the rotation; it has no
 *   accepted source. The body stands next to the callbacks of the turret shot
 *   class, but no direct caller was found.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1727C0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1727C0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 axis_20;
    char pad_2C[4];
    Vec3 position_30;
} Object;

typedef struct RenderState RenderState;

extern unsigned int D_001BE2CC;
extern unsigned int D_001A4444;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_08B9F8(RenderState *render, const Vec3 *position, unsigned int texture, unsigned int color, int flags,
                        float width, float height, float cosine, float sine, float a, float b, float c, float d);

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline void AddScaled(Vec3 *out, const Vec3 *base, const Vec3 *axis, float distance)
{
    out->x = base->x + axis->x * distance;
    out->y = base->y + axis->y * distance;
    out->z = base->z + axis->z * distance;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656612873077392578125e-10f * range + low;
}

static inline void GetSineCosine(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline void SetColorMask(unsigned int mask)
{
    D_001A4444 = mask;
}

void func_1727C0(RenderState *render, Object *object)
{
    Vec3 position;
    unsigned int i;

    AddScaled(&position, &object->position_30, &object->axis_20, 0.2f);
    for (i = 0; i < 3; i++) {
        float width = RandomRange(0.5f, 0.75f);
        float height = RandomRange(0.2f, 0.5f);
        float sine;
        float cosine;

        GetSineCosine(RandomRange(-3.1415927f, 3.1415927f), &sine, &cosine);
        SetColorMask(0xFFFFFFFF);
        func_08B9F8(render, &position, D_001BE2CC, 0xFFFFFFFF, 0, width, height, cosine, sine, 0.5f, 1.0f, 0.0f, 1.0f);
    }
}
