/* USA LEVEL_01.REL:0x0EF2D8. Measured with pinned.
 * Linked 888 of 976 bytes with 235 differing words.
 * First difference at +0x18.
 * Reopen after recovering the stack argument lifetimes and cross-level bindings for the three emitters.
 */
struct ParticlePosition {
    float x, y, z;
};

struct ParticleSlot {
    struct ParticleSlot *next;
    struct ParticlePosition position;
    float remaining;
    float fraction[3];
    struct ParticlePosition velocity;
    float extra;
};

struct ParticleBucket {
    struct ParticleSlot *active;
    struct ParticleSlot *free;
};

struct ParticlePool {
    struct ParticlePool *next;
    unsigned int unknown_04[2];
    struct ParticleBucket *bucket;
    int count;
};

struct ParticleSettings {
    float lifetime;
    float first_rate, first_low, first_high;
    unsigned char first_config[0x28];
    float second_rate, second_low, second_high;
    unsigned char second_config[0x2c];
    float third_rate, third_low, third_high;
    unsigned int unknown_7c;
    unsigned char third_config[0x38];
    unsigned char third_extra[1];
};

struct ParticleSystem {
    unsigned int unknown_00[2];
    struct ParticlePool *pools;
    unsigned int unknown_0c[4];
    int first_emitter, second_emitter, third_emitter;
    unsigned int unknown_28;
    const struct ParticleSettings *settings;
};

struct MovingEmission {
    struct ParticlePosition position;
    float low, high;
    struct ParticlePosition velocity;
    float extra;
    const void *config;
};

struct PointEmission {
    struct ParticlePosition position;
    float low, high;
    const void *config;
    const void *extra;
};

extern float floorf(float value);
extern void func_0E6848(int emitter, struct MovingEmission *params, int count,
                       float first, float step);
extern void func_0FD168(int emitter, struct MovingEmission *params, int count,
                       float first, float step);
extern void func_0F9B18(int emitter, struct PointEmission *params, int count,
                       float first, float step);
extern void func_0EEEF8(struct ParticleSlot *slot);

void func_0EF2D8(struct ParticleSystem *system)
{
    const struct ParticleSettings *settings = system->settings;
    int first_emitter = system->first_emitter;
    int second_emitter = system->second_emitter;
    int third_emitter = system->third_emitter;
    struct ParticlePool *pool = system->pools;
    struct MovingEmission first, second;
    struct PointEmission third;
    float first_rate = settings->first_rate;
    float second_rate = settings->second_rate;
    float third_rate = settings->third_rate;
    float inverse_first = 1.0f / first_rate;
    float inverse_second = 1.0f / second_rate;
    float inverse_third = 1.0f / third_rate;
    float inverse_lifetime = 1.0f / settings->lifetime;

    first.low = settings->first_low;
    first.high = settings->first_high;
    first.config = settings->first_config;
    second.low = settings->second_low;
    second.high = settings->second_high;
    second.config = settings->second_config;
    third.low = settings->third_low;
    third.high = settings->third_high;
    third.config = settings->third_config;
    third.extra = settings->third_extra;

    while (pool != 0) {
        struct ParticleBucket *bucket = pool->bucket;
        struct ParticleSlot **link = &bucket->active;
        struct ParticleSlot *slot = *link;
        int count = pool->count;

        while (slot != 0) {
            struct ParticleSlot *next = slot->next;
            float remaining = slot->remaining - 0.033333335f;
            slot->remaining = remaining;

            if (0.0f < remaining) {
                float life = remaining * inverse_lifetime;
                float inverse_life = 1.0f / life;
                float fraction, total, whole, step;

                first.position = slot->position;
                first.velocity = slot->velocity;
                first.extra = slot->extra;
                fraction = slot->fraction[0];
                total = fraction + first_rate * life;
                step = inverse_first * inverse_life;
                whole = floorf(total);
                if (0.0f < whole) {
                    func_0E6848(first_emitter, &first, (int)whole, (1.0f - fraction) * step, step);
                    total -= whole;
                }
                slot->fraction[0] = total;

                second.position = slot->position;
                second.velocity = slot->velocity;
                second.extra = slot->extra;
                fraction = slot->fraction[1];
                total = fraction + second_rate * life;
                step = inverse_second * inverse_life;
                whole = floorf(total);
                if (0.0f < whole) {
                    func_0FD168(second_emitter, &second, (int)whole, (1.0f - fraction) * step, step);
                    total -= whole;
                }
                slot->fraction[1] = total;

                third.position = slot->position;
                fraction = slot->fraction[2];
                total = fraction + third_rate * life;
                step = inverse_third * inverse_life;
                whole = floorf(total);
                if (0.0f < whole) {
                    func_0F9B18(third_emitter, &third, (int)whole, (1.0f - fraction) * step, step);
                    total -= whole;
                }
                slot->fraction[2] = total;
                link = &slot->next;
            } else {
                --count;
                func_0EEEF8(slot);
                *link = next;
                slot->next = bucket->free;
                bucket->free = slot;
            }
            slot = next;
        }
        pool->count = count;
        pool = pool->next;
    }
}
