/* RAC5 role
 * Symbol: func_18A0E8
 * Name: DrawSparkGlow
 * Kind: descriptive
 * Subsystem: Effects / Sparks
 * Confidence: high
 * Behavior: Draws ten green glow sprites of size one around a spark. The
 *   places come from a table of ten offsets along the right and the forward
 *   axis of the spark. The opacity of the sprites is the intensity mapped to
 *   the range 0 to 68.
 * Evidence: func_0989B0 queues a sprite for every enabled view with a
 *   position, a size, a texture and a color, and func_1DA670 converts a float
 *   to an unsigned integer. The accepted update of the attached sparks calls
 *   the function with the remaining life of the spark. The table is
 *   D_00211318.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18A0E8; one complete USA placement
 */

/* LEVEL_05.REL:0x18A0E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    char pad_0C[0x14];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
} Spark;

typedef struct {
    float side;
    float ahead;
} Offset;

extern Offset D_00211318[10];
extern unsigned int D_001F7804;

extern unsigned int func_1DA670(float value);
extern void func_0989B0(Vec3 *position, float width, float height, unsigned int texture, int color, int depth);

static __inline__ unsigned int Lerp(const unsigned int *low, const unsigned int *high, float t)
{
    return func_1DA670((*high - *low) * t) + *low;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_18A0E8(Spark *spark, float intensity)
{
    Vec3 position;
    unsigned int low = 0;
    unsigned int high = 68;
    unsigned int color;
    unsigned int i;

    color = (Lerp(&low, &high, intensity) << 24) | 0x33FF33;
    for (i = 0; i < 10; i++) {
        AddScaled(&position, &spark->position, &spark->right, D_00211318[i].side);
        AddScaled(&position, &position, &spark->forward, D_00211318[i].ahead);
        func_0989B0(&position, 1.0f, 1.0f, D_001F7804, color, 100);
    }
}
