/*
 * Update live particle groups, positional sound and secondary emissions.
 * The division-padding profile produces 2148 of 2368 bytes, first
 * differing at +0x0. Reopen by tracing the region-intersection outputs
 * and the lifetimes across the two square-root paths.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vector;

typedef struct {
    unsigned char reserved_00[0x10];
    unsigned char hit_data[12];
} ParticleRef;

typedef struct {
    float life;
    float decay;
    Vector position;
    Vector velocity;
    float size;
    ParticleRef *ref;
} Particle;

typedef struct ParticleBatch ParticleBatch;
struct ParticleBatch {
    ParticleBatch *previous;
    ParticleBatch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
};

typedef struct {
    Vector position;
    unsigned int color;
    unsigned int size;
} SecondaryParticle;

typedef struct {
    unsigned char reserved_00[0x44050];
    Vector position;
    float radius;
} ContactRegion;

typedef struct {
    unsigned char reserved_00[0x30];
    Vector position;
} Listener;

typedef struct {
    unsigned char reserved_00[8];
    float f08;
    float f0C;
    float f10;
    unsigned char reserved_14[0x14];
    float volume;
} SoundPreset;

typedef struct SoundState SoundState;
typedef struct SoundLink SoundLink;
struct SoundLink {
    SoundLink *next;
    SoundLink *previous;
};

typedef struct {
    SoundState *state;
    SoundLink voices;
    int count;
    float range_squared;
} SoundCue;

typedef struct Voice Voice;
struct Voice {
    unsigned char reserved_00[0x14];
    float volume;
    unsigned char reserved_18[0x0C];
    Vector position;
};

extern ContactRegion D_002A8B58;
extern const Listener D_00177D78;
extern const SoundPreset D_0015D5C8[];
extern SoundCue D_002F2FE0[];
extern Voice *D_002F2CF0;
extern int D_002F2D08;
extern Vector D_002ECBA8;
extern unsigned int D_00170C08[];
extern unsigned char D_0016C5D8[];
extern int rand(void);
extern void func_115318(int effect, const Vector *position, unsigned char *parameters,
                       const Vector *direction);
extern Voice *func_12B2C0(int index, SoundCue *cue, const Vector *position, Voice **slot,
                          float f0C, float f10, float volume, float f08);
extern void func_12B488(void *slot, int index);
extern void func_137228(void *position, void *velocity, void *data);
extern SecondaryParticle *func_07B5A8(int *written, int group, int requested);

static __inline__ float distance_squared(const Vector *a, const Vector *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ float next_sample(float value, float quotient)
{
    return __builtin_fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_121D40(ParticleBatch *head)
{
    ParticleBatch *batch;
    Vector region = D_002A8B58.position;
    float radius_squared = D_002A8B58.radius * D_002A8B58.radius;
    float sound_weight = 0.0f;
    int remaining = 0;
    int group;
    float sample;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->records + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            float life = particle->life - particle->decay;
            Vector position;
            float distance2;

            if (life <= 0.0f) {
                --end;
                *particle = *end;
                continue;
            }

            position.x = particle->position.x + particle->velocity.x;
            position.y = particle->position.y + particle->velocity.y;
            position.z = particle->position.z + particle->velocity.z;
            particle->position = position;
            distance2 = distance_squared(&region, &position);
            if (distance2 < radius_squared) {
                Vector velocity = particle->velocity;
                float speed2 = velocity.x * velocity.x + velocity.y * velocity.y
                             + velocity.z * velocity.z;
                float inverse = 1.0f / __builtin_sqrtf(speed2);
                Vector direction;

                velocity.x *= inverse;
                velocity.y *= inverse;
                velocity.z *= inverse;
                direction.x = -velocity.x;
                direction.y = -velocity.y;
                direction.z = -velocity.z;
                func_115318(1, &position, D_0016C5D8, &direction);
                if (!(D_002F2FE0[0x1C].range_squared
                      < distance_squared(&D_00177D78.position, &position))) {
                    const SoundPreset *preset = &D_0015D5C8[0x1C];

                    func_12B2C0(0x1C, &D_002F2FE0[0x1C], &position, 0,
                                preset->f0C, preset->f10, preset->volume, preset->f08);
                }
                --end;
                func_137228(&position, &velocity, particle->ref->hit_data);
                *particle = *end;
                continue;
            }

            if (distance2 < 400.0f) {
                float amount = 20.0f - __builtin_sqrtf(distance2);

                amount += __builtin_fabsf(amount);
                sound_weight += (amount + 28.0f - __builtin_fabsf(28.0f - amount)) * 0.25f;
            }
            particle->life = life;
            ++particle;
        } while (particle != end);

        batch->count = end - first;
        remaining += end - first;
    }

    sound_weight *= 0.014285714f;
    if (sound_weight > 0.02f) {
        SoundCue *cue = &D_002F2FE0[0x1A];
        const SoundPreset *preset = &D_0015D5C8[0x1A];
        float distance2;

        sound_weight = sound_weight < 1.0f ? sound_weight : 1.0f;
        distance2 = distance_squared(&D_00177D78.position, &D_002ECBA8);
        if (D_002F2CF0 == 0) {
            if (!(cue->range_squared < distance2)) {
                func_12B2C0(0x1A, cue, &D_002ECBA8, &D_002F2CF0,
                            preset->f0C, preset->f10, preset->volume * sound_weight,
                            preset->f08);
            }
        } else {
            D_002F2CF0->position = D_002ECBA8;
            if (cue->range_squared <= distance2)
                func_12B488(&D_002F2CF0, 0x1A);
        }
        if (D_002F2CF0 != 0)
            D_002F2CF0->volume = preset->volume * sound_weight;
    } else {
        func_12B488(&D_002F2CF0, 0x1A);
    }

    if (remaining > 0) {
        SecondaryParticle *out;
        SecondaryParticle *end;
        int count;

        group = D_002F2D08;
        sample = (float)rand();
        out = func_07B5A8(&count, group, remaining);
        if (count == 0)
            return;
        end = out + count;
        remaining -= count;

        for (batch = head->next; batch != head; batch = batch->next) {
            Particle *particle = batch->records + batch->first;
            Particle *stop = particle + batch->count;

            for (; particle != stop; ++particle) {
                Vector position = particle->position;
                int size;
                int color_index;
                float quotient;

                if (out == end) {
                    out = func_07B5A8(&count, group, remaining);
                    if (count == 0)
                        return;
                    end = out + count;
                    remaining -= count;
                }

                out->position.x = position.x + (sample * 1.8626452e-10f - 0.2f);
                quotient = (float)(int)(sample * 7.8263793e-6f);
                sample = next_sample(sample, quotient);
                out->position.y = position.y + (sample * 1.8626452e-10f - 0.2f);
                quotient = (float)(int)(sample * 7.8263793e-6f);
                sample = next_sample(sample, quotient);
                out->position.z = position.z + (sample * 1.8626452e-10f - 0.2f);
                quotient = (float)(int)(sample * 7.8263793e-6f);
                sample = next_sample(sample, quotient);

                size = (int)(sample * 7.4505806e-9f + 40.0f);
                out->size = (unsigned int)size << 24;
                quotient = (float)(int)(sample * 7.8263793e-6f);
                sample = next_sample(sample, quotient);
                color_index = (int)(sample * 3.7206336e-9f);
                out->color = D_00170C08[color_index] | ((unsigned int)(255 - 255 % size) << 24);
                ++out;
            }
        }
    }
}
