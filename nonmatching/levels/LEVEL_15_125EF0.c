/* USA LEVEL_15.REL and LEVEL_21.REL [0x125EF0, 0x126280).
 * The pinned GNU EE route with -O2 -G0 links 892 of 912 bytes at both
 * placements. There are 198 differing words, starting at +0x0C in the
 * entry saves. Reopen with a measured explanation for the live ranges of
 * the trail cursor, the origin and the span saved across the allocator.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle {
    float time;
    Vec3 position;
    Vec3 destination;
    Vec3 bend;
    float rotation_x;
    float rotation_y;
    float rotation_cos;
    float rotation_sin;
} Particle;

typedef struct Batch {
    void *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    char pad_00[0x20];
    float time_step;
} Timing;

typedef struct {
    char pad_00[0xC];
    float trail_step;
} TrailSettings;

typedef struct TrailParticle {
    float opacity;
    Vec3 position;
    TrailSettings *settings;
} TrailParticle;

typedef struct System {
    void *previous;
    Batch *next;
    char pad_08[0xC];
    Timing *timing;
    int trail_index;
    TrailSettings *settings;
    Vec3 origin;
    unsigned int expired;
} System;

extern void *func_07B5A8(int *emitted, int index, int count);
extern TrailParticle *func_07B678(int *count, int index);

/* On allocation failure the reservation base is cleared while the old cursor
   is retained. Use the original 32-bit address calculation for that case. */
static __inline__ int TrailDistance(const TrailParticle *cursor, const TrailParticle *base)
{
    unsigned int bytes = (unsigned int)cursor - (unsigned int)base;

    return (int)(bytes * 0xCCCCCCCDU) >> 2;
}

static __inline__ unsigned short BatchDistance(unsigned int cursor, unsigned int base)
{
    return (unsigned short)((int)((cursor - base) * 0xB6DB6DB7U) >> 3);
}

void func_125EF0(System *system)
{
    TrailParticle *start = 0;
    TrailParticle *out = 0;
    TrailParticle *out_end = 0;
    TrailSettings *settings = system->settings;
    float time_step = system->timing->time_step;
    float fade = settings->trail_step * 0.25f;
    const Vec3 *origin = &system->origin;
    Batch *batch;
    int emit_result;
    int available;
    int final_result;

    for (batch = system->next; batch != (Batch *)system; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;
        unsigned int first_address = (unsigned int)first;
        do {
            float time = particle->time - time_step;

            if (time < 0.0f) {
                first_address += sizeof(Particle);
                ++particle;
                ++system->expired;
                continue;
            }

            {
                float weight = time * time;
                float remainder = 1.0f - weight;
                float bend_weight = weight * remainder;
                float destination_weight = weight * weight;
                float origin_weight = remainder * remainder;
                float position_x, position_y, position_z;
                float step_x, step_y, step_z;
                float trail_x, trail_y, trail_z;
                float opacity = 1.0f;
                float rotation_x = particle->rotation_x;
                float rotation_y = particle->rotation_y;
                float rotation_cos = particle->rotation_cos;
                float rotation_sin = particle->rotation_sin;
                int segments = 4;

                particle->time = time;
                particle->rotation_y = rotation_cos * rotation_y + rotation_sin * rotation_x;
                particle->rotation_x = rotation_cos * rotation_x - rotation_sin * rotation_y;

                position_x = particle->destination.x * destination_weight
                             + particle->bend.x * bend_weight + origin->x * origin_weight;
                position_y = particle->destination.y * destination_weight
                             + particle->bend.y * bend_weight + origin->y * origin_weight;
                position_z = particle->destination.z * destination_weight
                             + particle->bend.z * bend_weight + origin->z * origin_weight;
                step_x = (position_x - particle->position.x) * 0.25f;
                step_y = (position_y - particle->position.y) * 0.25f;
                step_z = (position_z - particle->position.z) * 0.25f;
                trail_x = position_x;
                trail_y = position_y;
                trail_z = position_z;
                do {
                    if (out == out_end) {
                        int used = TrailDistance(out, start);

                        if (used != 0)
                            func_07B5A8(&emit_result, system->trail_index, used);
                        start = func_07B678(&available, system->trail_index);
                        if (available == 0) {
                            first_address = (unsigned int)end;
                            break;
                        }
                        out = start;
                        out_end = start + available;
                    }
                    trail_x -= step_x;
                    trail_y -= step_y;
                    trail_z -= step_z;
                    out->position.x = trail_x;
                    out->position.y = trail_y;
                    out->position.z = trail_z;
                    out->opacity = opacity;
                    opacity -= fade;
                    out->settings = settings;
                    ++out;
                } while (--segments != 0);
                particle->position.x = position_x;
                particle->position.y = position_y;
                particle->position.z = position_z;
            }
            ++particle;
        } while (particle != end);
        batch->count = BatchDistance((unsigned int)end, first_address);
        batch->first = BatchDistance(first_address, (unsigned int)batch->particles);
    }
    if (TrailDistance(out, start) != 0)
        func_07B5A8(&final_result, system->trail_index, TrailDistance(out, start));
}
