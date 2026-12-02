/* USA LEVEL_01.REL:0x0E3820. Measured with pinned.
 * Linked 676 of 708 bytes with 143 differing words.
 * First difference at +0x0.
 * Reopen after qualifying the level-specific callee-save code generation and resolving the allocator call roles.
 */
struct EmitterVector {
    float x, y, z;
};

struct EmitterTextureSlot {
    unsigned short id;
    unsigned short unknown;
};

struct EmitterMotion {
    struct EmitterVector end_position;
    float field_0c;
    float duration;
    float sine, cosine;
    float field_1c;
    float field_20;
    float field_24;
    unsigned int color;
    float alpha_rate;
    unsigned short texture_index;
    unsigned char style;
    unsigned char mode;
};

struct EmitterParticle {
    void (*update)(struct EmitterParticle *);
    unsigned short unknown_04;
    unsigned short flags;
    unsigned int color;
    struct EmitterVector position;
    float field_18;
    float random_sine, random_cosine;
    struct EmitterMotion motion;
};

extern struct EmitterTextureSlot D_00297DC0[];
extern unsigned int D_002068BC;
extern void *func_093988(int group, int count, unsigned int texture, int kind);
extern void func_0E4F40(struct EmitterParticle *particle);
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);

struct EmitterParticle *func_0E3820(int group, const struct EmitterVector *start,
                                   const struct EmitterVector *end,
                                   unsigned int color, int count,
                                   int texture_index, unsigned char style,
                                   int legacy_flag, unsigned short flags,
                                   unsigned char mode, float field_18,
                                   float field_20, float field_0c,
                                   float duration, float angle,
                                   float field_1c, float field_24)
{
    struct EmitterParticle *p = func_093988(group, count, D_00297DC0[texture_index].id, 0);
    float random_angle, sine, cosine;

    if (p == 0)
        return 0;

    p->field_18 = field_18;
    p->color = color;
    p->update = func_0E4F40;

    random_angle = (float)rand() * 4.656613e-10f * 6.2831855f - 3.1415927f;
    cosine = cosf(random_angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (random_angle < 0.0f)
        sine = -sine;
    p->random_cosine = cosine;
    p->random_sine = sine;
    p->flags = flags;
    p->position.x = start->x;
    p->position.y = start->y;
    p->position.z = start->z;
    p->motion.end_position.x = end->x;
    p->motion.end_position.y = end->y;
    p->motion.field_20 = field_20;
    p->motion.field_0c = field_0c;
    p->motion.duration = duration;
    p->motion.end_position.z = end->z;

    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    p->motion.sine = sine;
    p->motion.cosine = cosine;
    p->motion.field_1c = field_1c;
    p->motion.field_24 = field_24;
    p->motion.texture_index = texture_index;
    p->motion.style = style;
    p->motion.mode = mode;
    p->motion.color = color;
    ++D_002068BC;
    p->motion.alpha_rate = (float)(color >> 24) / duration;
    return p;
}
