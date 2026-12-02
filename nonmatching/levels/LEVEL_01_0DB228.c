/* USA LEVEL_01.REL:0x0DB228. Measured with gnu-ee-trial-divpad.
 * Linked 548 of 552 bytes with 108 differing words.
 * First difference at +0x8.
 * Reopen after binding the allocator, matrix helper and callback in every level and recovering the float reload order.
 */
struct SpawnVector {
    float x, y, z;
};

struct SpawnMatrix {
    float row[4][4];
};

struct TextureSlot {
    unsigned short id;
    unsigned short unknown;
};

struct SpawnMotion {
    struct SpawnVector local_position;
    struct SpawnVector velocity;
    float lifetime;
    float period;
    float sine, cosine;
    unsigned int start_alpha, end_alpha;
    float field_30;
    const struct SpawnMatrix *matrix;
    float field_38;
    float tick_fraction;
};

struct SpawnParticle {
    void (*update)(struct SpawnParticle *);
    unsigned int unknown_04;
    unsigned int color;
    struct SpawnVector position;
    float field_18;
    float rotated_x, rotated_y;
    struct SpawnMotion motion;
};

extern struct TextureSlot D_00297DC0[];
extern void *func_093988(int group, int count, unsigned int texture, int kind);
extern void func_0DB450(struct SpawnParticle *particle);
extern void func_125E78(struct SpawnVector *out, const struct SpawnMatrix *matrix,
                        const struct SpawnVector *position);
extern float cosf(float value);
extern float sqrtf(float value);

void func_0DB228(int group, const struct SpawnVector *origin,
                const struct SpawnVector *direction, unsigned int start_color,
                unsigned int end_color, const struct SpawnMatrix *matrix,
                int count, int texture_index, float speed, float field_18,
                float period, float field_30, float angle)
{
    struct SpawnParticle *particle;
    struct SpawnMotion *motion;
    float cosine, sine, rotated_x, rotated_y;

    particle = func_093988(group, count, D_00297DC0[texture_index].id, 0);
    if (particle == 0)
        return;

    particle->field_18 = field_18;
    particle->color = start_color;
    particle->update = func_0DB450;
    motion = &particle->motion;
    motion->local_position.x = origin->x;
    motion->local_position.y = origin->y;
    motion->period = period;
    motion->local_position.z = origin->z;
    motion->velocity.x = speed * direction->x;
    motion->velocity.y = speed * direction->y;
    motion->velocity.z = speed * direction->z;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    motion->sine = sine;
    motion->cosine = cosine;
    rotated_x = particle->rotated_x;
    rotated_y = particle->rotated_y;
    particle->rotated_x = motion->cosine * rotated_x + motion->sine * rotated_y;
    particle->rotated_y = motion->cosine * rotated_y - motion->sine * rotated_x;
    motion->start_alpha = start_color >> 24;
    motion->end_alpha = end_color >> 24;
    motion->field_30 = field_30;
    motion->lifetime = period;
    motion->field_38 = 0.0f;
    motion->matrix = matrix;
    motion->tick_fraction = 0.033333335f / motion->period;

    if (matrix != 0) {
        func_125E78(&particle->position, matrix, &motion->local_position);
    } else {
        particle->position.x = motion->local_position.x;
        particle->position.y = motion->local_position.y;
        particle->position.z = motion->local_position.z;
    }
}
