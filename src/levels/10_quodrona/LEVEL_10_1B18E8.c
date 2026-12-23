/* RAC5 role
 * Symbol: func_1B18E8
 * Name: DrawRandomGlow
 * Kind: descriptive
 * Subsystem: Effects / Glow
 * Confidence: high
 * Behavior: Draws three glow quads at a point 0.2 of the object's velocity
 *   ahead of its position. Every quad gets a new random width, height and
 *   rotation on each call.
 * Evidence: The three calls to func_09B7D8 use the texture word D_00211A5C
 *   and full white, with half widths of 0.5 to 0.75 and half heights of 0.2 to
 *   0.5. Which object has this glow is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B18E8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B18E8 */
typedef struct View View;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 velocity;
    char pad_2C[4];
    Vec3 position;
} Moby;

extern unsigned int D_00211A5C;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_09B7D8(const View *view, const Vec3 *point, unsigned int texture, unsigned int rgba, int depth_bias,
                        float half_width, float half_height, float cosine, float sine,
                        float u0, float u1, float v0, float v1);

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float GetSine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void func_1B18E8(const View *view, const Moby *moby)
{
    Vec3 position;
    unsigned int i;

    AddScaled(&position, &moby->position, &moby->velocity, 0.2f);
    for (i = 0; i < 3; i++) {
        float half_width = RandomFloat(0.5f, 0.75f);
        float half_height = RandomFloat(0.2f, 0.5f);
        float angle = RandomFloat(-3.1415927f, 3.1415927f);
        float cosine = cosf(angle);
        float sine = GetSine(angle, cosine);

        func_09B7D8(view, &position, D_00211A5C, 0xFFFFFFFF, 0, half_width, half_height, cosine, sine,
                    0.5f, 1.0f, 0.0f, 1.0f);
    }
}
