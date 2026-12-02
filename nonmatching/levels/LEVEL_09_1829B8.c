/* USA LEVEL_09:0x1829B8. Emits the queued actor draw effect using three random pairs.
 * The pinned GNU EE profile at -O2 -G0 links 336 of 352 bytes, with 83
 * differing words from +0x4. Revisit the X offset join and the two rand
 * relocation sites before changing the effect helper's parameters.
 */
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

void func_1829B8(RenderState *render, EffectActor *actor)
{
    EffectState *state = actor->state;
    float offset;
    Vec3 position;
    unsigned int i;

    if (actor->config->extended_offset) {
        offset = 0.75f;
        position.x = actor->position.x + actor->axis.x * offset;
    } else {
        offset = 0.3f;
        position.x = actor->position.x + actor->axis.x * offset;
    }
    position.y = actor->position.y + actor->axis.y * offset;
    position.z = actor->position.z + actor->axis.z * offset;

    for (i = 0; i < 3; ++i) {
        float scale_x = (1.0f + rand() * 4.656612873077392578125e-10f) * state->scale;
        float scale_y = (1.0f + rand() * 4.656612873077392578125e-10f) * state->scale;

        func_097BC0(render, &position, D_001F253C, 0xffffffffu, 0,
                    scale_x, scale_y, 0.5f, 1.0f, 0.0f, 1.0f);
    }
}
