/* RAC5 role
 * Symbol: func_1829B8
 * Name: DrawEngineGlowSprites
 * Kind: inferred
 * Subsystem: Effects / Glow sprites
 * Confidence: medium
 * Behavior: Draws three glow sprites in a row along the forward axis of an
 *   object. The first one sits 0.75 units and the next ones 0.3 units further
 *   along the axis, each with a random size between one and two times the
 *   object scale.
 * Evidence: func_097BC0 receives the render state, the position, the texture
 *   word D_001F253C, a color and the two sizes; it has no accepted source, so
 *   the meaning of its last parameters is not established. That the sprites
 *   belong to an engine is inferred from their position.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1829B8; one complete USA placement
 */

/* LEVEL_09.REL:0x1829B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char reserved[0x22];
    unsigned char extended_offset;
} EffectConfig;

typedef struct {
    unsigned char reserved[0x10];
    float scale;
} EffectState;

typedef struct {
    unsigned char reserved[0x20];
    Vec3 axis;
    unsigned char reserved_2c[4];
    Vec3 position;
    unsigned char reserved_3c[0x18];
    EffectConfig *config;
    EffectState *state;
} EffectActor;

typedef struct RenderState RenderState;

extern unsigned int D_001F253C;
extern int rand(void);
extern void func_097BC0(RenderState *render, const Vec3 *position,
                        unsigned int effect, unsigned int color, int flags,
                        float scale_x, float scale_y, float z, float alpha,
                        float rotation, float intensity);

static inline void AddScaled(Vec3 *out, const Vec3 *base, const Vec3 *axis, float distance)
{
    out->x = base->x + axis->x * distance;
    out->y = base->y + axis->y * distance;
    out->z = base->z + axis->z * distance;
}

static inline float Random(void)
{
    return rand() * 4.656612873077392578125e-10f;
}

static inline float RandomRange(float low, float high)
{
    return Random() * (high - low) + low;
}

void func_1829B8(RenderState *render, EffectActor *actor)
{
    EffectState *state = actor->state;
    Vec3 position;
    unsigned int i;

    if (actor->config->extended_offset)
        AddScaled(&position, &actor->position, &actor->axis, 0.75f);
    else
        AddScaled(&position, &actor->position, &actor->axis, 0.3f);
    for (i = 0; i < 3; ++i) {
        float width = RandomRange(1.0f, 2.0f) * state->scale;
        float height = RandomRange(1.0f, 2.0f) * state->scale;

        func_097BC0(render, &position, D_001F253C, 0xffffffffu, 0,
                    width, height, 0.5f, 1.0f, 0.0f, 1.0f);
    }
}
