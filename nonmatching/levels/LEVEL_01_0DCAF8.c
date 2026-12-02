/* USA LEVEL_01.REL:0x0DCAF8. Measured with gnu-ee-trial-divpad.
 * Linked 736 of 808 bytes with 182 differing words.
 * First difference at +0x0.
 * Reopen after recovering the live ranges across the random and trigonometric calls.
 */
struct RadialVector {
    float x, y, z;
};

struct RadialTextureSlot {
    unsigned short id;
    unsigned short unknown;
};

struct RadialMotion {
    struct RadialVector velocity;
    float age;
    float inverse_lifetime;
    unsigned int start_color;
    unsigned int end_color;
    float field_1c;
    float sine, cosine;
    float field_28;
    float tick_fraction;
};

struct RadialParticle {
    void (*update)(struct RadialParticle *);
    unsigned int unknown_04;
    unsigned int color;
    struct RadialVector position;
    float field_18;
    float unknown_1c, unknown_20;
    struct RadialMotion motion;
};

extern struct RadialTextureSlot D_00297DC0[];
extern void *func_093988(int group, int count, unsigned int texture, int kind);
extern void func_0DCE20(struct RadialParticle *particle);
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);

void func_0DCAF8(int group, const struct RadialVector *origin,
                unsigned int start_color, unsigned int end_color,
                int texture_index, float radius, float lifetime,
                float field_18, float field_1c, float angle)
{
    struct RadialParticle *p = func_093988(group, 1, D_00297DC0[texture_index].id, 0);
    float azimuth, sine, cosine, horizontal;
    float inverse_lifetime;

    if (p == 0)
        return;

    p->field_18 = field_18;
    p->color = start_color;
    p->update = func_0DCE20;
    p->position.z = (float)rand() * 9.313226e-10f - 1.0f;
    azimuth = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(azimuth);
    sine = sqrtf(1.0f - cosine * cosine);
    if (azimuth < 0.0f)
        sine = -sine;
    horizontal = sqrtf(1.0f - p->position.z * p->position.z);
    inverse_lifetime = 1.0f / lifetime;

    p->position.x = cosine * horizontal;
    p->position.y = sine * horizontal;
    p->position.x *= radius;
    p->position.y *= radius;
    p->position.z *= radius;
    p->position.x += origin->x;
    p->position.y += origin->y;
    p->position.z += origin->z;
    p->motion.start_color = start_color;
    p->motion.end_color = end_color;
    p->motion.field_1c = field_1c;
    p->motion.age = 0.0f;
    p->motion.inverse_lifetime = inverse_lifetime;

    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    p->motion.sine = sine;
    p->motion.cosine = cosine;
    p->motion.velocity.x = origin->x - p->position.x;
    p->motion.velocity.y = origin->y - p->position.y;
    p->motion.velocity.z = origin->z - p->position.z;
    p->motion.velocity.x *= lifetime;
    p->motion.field_28 = 0.0f;
    p->motion.velocity.y *= lifetime;
    p->motion.velocity.z *= lifetime;
    p->motion.tick_fraction = 0.033333335f / p->motion.inverse_lifetime;
}
