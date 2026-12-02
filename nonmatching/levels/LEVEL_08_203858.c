/* USA LEVEL_08.REL [0x203858, 0x203B20).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_08: 700/712 linked bytes, 175 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the original aligned/unaligned block-copy lowering and compare the two rand
 * relocation offsets.
 */

typedef struct Particle Particle;
typedef struct Batch Batch;

struct Particle {
    float transform[16];
    float velocity[3];
    unsigned int bounces;
    float axis[3];
    float angle;
};

struct Batch {
    Batch *next;
    char pad04[8];
    Particle *particles;
    int count;
};

typedef struct {
    float gravity;
    float verticalRetention;
    float horizontalRetention;
} Motion;

typedef struct {
    char pad00[8];
    Batch *batches;
    char pad0C[0xD8];
    float floorOffset;
    float floorCenter;
    const Motion *motion;
} Emitter;

extern void func_135320(void *rotation, float *axis, float angle);
extern void func_136C80(float *out, float *matrix, float *rotation);
extern int rand(void);

void func_203858(Emitter *emitter)
{
    Batch *batch = emitter->batches;
    float lower = emitter->floorCenter - emitter->floorOffset;
    float upper = emitter->floorCenter + emitter->floorOffset;
    float gravity = emitter->motion->gravity;
    float vertical = -emitter->motion->verticalRetention;
    float horizontal = emitter->motion->horizontalRetention;

    while (batch != 0) {
        Particle *particle = batch->particles;
        Particle *end = particle + batch->count;

        do {
            float y;
            if (0.0001f < __builtin_fabsf(particle->angle)) {
                float rotation[12];
                func_135320(rotation, particle->axis, particle->angle);
                func_136C80(particle->transform, particle->transform, rotation);
            }
            particle->velocity[1] -= gravity;
            y = particle->transform[13] + particle->velocity[1];
            particle->transform[13] = y;
            particle->transform[12] += particle->velocity[0];
            particle->transform[14] += particle->velocity[2];

            if (particle->bounces != 0) {
                if (y < upper) {
                    particle->transform[13] = upper;
                    particle->velocity[2] *= horizontal;
                    particle->velocity[1] *= vertical;
                    particle->velocity[0] *= horizontal;
                    particle->angle *= (float)rand() * 4.6566129e-10f + 0.5f;
                    if ((float)rand() * 4.6566129e-10f < 0.3f)
                        particle->angle = -particle->angle;
                    --particle->bounces;
                }
                ++particle;
            } else if (y < lower) {
                --end;
                *particle = *end;
            } else {
                ++particle;
            }
        } while (particle != end);
        batch->count = end - batch->particles;
        batch = batch->next;
    }
}
