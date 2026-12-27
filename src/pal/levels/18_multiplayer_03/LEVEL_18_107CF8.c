/* RAC5 role
 * Symbol: func_107CF8
 * Name: UpdateGlowGroup
 * Kind: descriptive
 * Subsystem: Effects / Glow particles
 * Confidence: medium
 * Behavior: Animates a group of eight glow particles in three steps. The
 *   first call creates them around the owner: four mirrored pairs of positions
 *   with one colour, and four with other colours and sizes. The next calls
 *   raise the opacity of all eight from zero to their stored values over sixty
 *   updates. After that the opacity follows a slow cosine wave below the
 *   stored value.
 * Evidence: func_0CB940 creates one particle in the pool stored at
 *   D_001B5E70 and keeps a pointer to the colour word it should follow.
 *   D_001CE5B8 holds the eight opacity values. The meaning of the first float
 *   parameter beyond an offset along z is not established.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x108F48
 */

/* LEVEL_18.REL:0x108F48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int colors_00[8];
    float timer_20;
    unsigned char state_24;
} Glow;

typedef struct {
    int pool_00;
} PoolRef;

extern Vec3 D_001B5E50;
extern Vec3 D_001B5E60;
extern PoolRef D_001B5E70;
extern Vec3 D_001CE598;
extern Vec3 D_001CE5A8;
extern unsigned int D_001CE5B8[8];

extern float fmodf(float x, float y);
extern float cosf(float x);
extern unsigned int func_1981B8(float value);
extern void func_0CB940(int pool, float size, float pitch, int first_color, void *owner, Vec3 *pos, float speed, unsigned int *color, float f15, float f16);

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ float WrapAngle(float a)
{
    a = fmodf(a, 6.2831854820251465f);
    if (a < 0.0f) {
        a = a + 6.2831854820251465f;
    }
    return a;
}

static __inline__ unsigned int SetAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

void func_107CF8(float offset, void *owner, Glow *glow)
{
    switch (glow->state_24) {
    case 0:
        glow->state_24 = 1;
        D_001B5E50.z += offset;
        glow->colors_00[0] = 0x50000080;
        func_0CB940(D_001B5E70.pool_00, 0.15f, 0.0f, 0x50000080, owner, &D_001B5E50, -1.0f, &glow->colors_00[0], 0.0f, 0.0f);
        D_001B5E50.z -= offset;
        D_001B5E50.z = -D_001B5E50.z;
        D_001B5E50.z += offset;
        glow->colors_00[1] = 0x50000080;
        func_0CB940(D_001B5E70.pool_00, 0.15f, 0.0f, 0x50000080, owner, &D_001B5E50, -1.0f, &glow->colors_00[1], 0.0f, 0.0f);
        D_001B5E50.z -= offset;
        D_001B5E50.z = -D_001B5E50.z;
        D_001B5E50.z -= offset;
        glow->colors_00[2] = 0x50000080;
        func_0CB940(D_001B5E70.pool_00, 0.15f, 0.0f, 0x50000080, owner, &D_001B5E50, -1.0f, &glow->colors_00[2], 0.0f, 0.0f);
        D_001B5E50.z += offset;
        D_001B5E50.z = -D_001B5E50.z;
        D_001B5E50.z -= offset;
        glow->colors_00[3] = 0x50000080;
        func_0CB940(D_001B5E70.pool_00, 0.15f, 0.0f, 0x50000080, owner, &D_001B5E50, -1.0f, &glow->colors_00[3], 0.0f, 0.0f);
        D_001B5E50.z += offset;
        D_001B5E50.z = -D_001B5E50.z;
        glow->colors_00[4] = 0x40808000;
        func_0CB940(D_001B5E70.pool_00, 0.3f, 0.0f, 0x40808000, owner, &D_001CE598, -1.0f, &glow->colors_00[4], 0.0f, 0.0f);
        glow->colors_00[5] = 0x60808000;
        func_0CB940(D_001B5E70.pool_00, 0.25f, 0.0f, 0x60808000, owner, &D_001B5E60, -1.0f, &glow->colors_00[5], 0.0f, 0.0f);
        D_001B5E60.z = -D_001B5E60.z;
        glow->colors_00[6] = 0x60808000;
        func_0CB940(D_001B5E70.pool_00, 0.25f, 0.0f, 0x60808000, owner, &D_001B5E60, -1.0f, &glow->colors_00[6], 0.0f, 0.0f);
        D_001B5E60.z = -D_001B5E60.z;
        glow->colors_00[7] = 0x40808000;
        func_0CB940(D_001B5E70.pool_00, 0.175f, 0.0f, 0x40808000, owner, &D_001CE5A8, -1.0f, &glow->colors_00[7], 0.0f, 0.0f);
        break;
    case 1:
        {
            unsigned int i;
            float t;
            unsigned int rgb;
            float alpha;

            t = glow->timer_20 / 50.000996f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            for (i = 0; i < 8; i++) {
                alpha = Lerp(0.0f, (float)D_001CE5B8[i], t);
                rgb = glow->colors_00[i] & 0xFFFFFF;
                glow->colors_00[i] = rgb | (func_1981B8(alpha) << 24);
            }
            glow->timer_20 += 1.0f;
            if (glow->timer_20 >= 50.000996f) {
                glow->state_24 = 2;
                glow->timer_20 = 3.1415927410125732f;
            }
        }
        break;
    case 2:
        {
            unsigned int i;
            int level;

            glow->timer_20 = WrapAngle(glow->timer_20 + (0.05000000447034836f * STEP));
            level = (int)((cosf(glow->timer_20) + 1.0f) * 0.5f * 48.0f);
            for (i = 0; i < 8; i++) {
                glow->colors_00[i] = SetAlpha(glow->colors_00[i], D_001CE5B8[i] - level);
            }
        }
        break;
    }
}
