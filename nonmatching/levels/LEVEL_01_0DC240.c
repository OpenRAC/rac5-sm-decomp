/* USA LEVEL_01.REL:0x0DC240. Measured with gnu-ee-trial-divpad.
 * Linked 424 of 448 bytes with 90 differing words.
 * First difference at +0x8.
 * Reopen after resolving the original allocator setup and floating-point save order.
 */
struct ParticleDirection {
    float x, y, z;
};

struct TrailParticle {
    void (*update)(struct TrailParticle *);
    unsigned int unknown_04;
    unsigned int start_color;
    struct ParticleDirection start;
    float width;
    unsigned int end_color;
    struct ParticleDirection end;
    float end_width;
    struct ParticleDirection velocity;
    float age;
    float lifetime;
    float negative_distance;
    float field_48;
    unsigned int color;
    unsigned int end_color_arg;
    float field_54;
    float speed;
    float field_5c;
    float tick_fraction;
    unsigned char mode;
    unsigned char style;
    unsigned char group;
};

extern unsigned short D_00297DDC;
extern void *func_093BC8(int group, int count, unsigned int texture, int kind);
extern void func_0DC400(struct TrailParticle *particle);

void func_0DC240(unsigned char group, const struct ParticleDirection *origin,
                const struct ParticleDirection *direction, unsigned int color,
                unsigned int end_color, unsigned char mode, unsigned char style,
                int legacy_flag, float speed, float distance, float width,
                float field_48, float lifetime, float field_54)
{
    struct TrailParticle *p = func_093BC8(group, 1, D_00297DDC, 0);

    if (p != 0) {
        p->start_color = color;
        p->end_color = color;
        p->update = func_0DC400;
        p->start.x = origin->x;
        p->start.y = origin->y;
        p->end_width = width;
        p->start.z = origin->z;
        p->width = width;
        p->end.x = p->start.x + direction->x * distance;
        p->end.y = p->start.y + direction->y * distance;
        p->end.z = p->start.z + direction->z * distance;
        p->velocity.x = direction->x * speed;
        p->velocity.y = direction->y * speed;
        p->color = color;
        p->end_color_arg = end_color;
        p->negative_distance = -distance;
        p->field_48 = field_48;
        p->velocity.z = direction->z * speed;
        p->mode = mode;
        p->field_54 = field_54;
        p->age = 0.0f;
        p->lifetime = lifetime;
        p->style = style;
        p->tick_fraction = 0.033333335f / lifetime;
        p->group = group;
        p->speed = speed;
        p->field_5c = 0.0f;
    }
}
