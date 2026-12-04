/*
 * pinned links 452/480 bytes, 115 different words, first byte +0x8.
 * Recover the original out-count lifetimes and the unaligned snapshot. Keep
 * the separate 56-byte tail in the baseline.
 */
/* Emit three particle records from the last live entry and two supplied vectors. */
struct Vec3 {
    float x, y, z;
};

struct Particle {
    float weight;
    struct Vec3 position;
    struct Vec3 direction;
    float first;
    float second;
};

struct ParticleBuffer {
    char pad00[8];
    struct Particle *entries;
    unsigned short start;
    unsigned short count;
};

struct GroupState {
    char pad00[0x14];
    float extra;
};

struct Group {
    struct ParticleBuffer *buffer;
    struct Group *next;
    char pad08[0x0c];
    struct GroupState *state;
};

struct Emission {
    struct Vec3 position;
    struct Vec3 direction;
    float first;
    float second;
};

extern char *func_0886B0(char *, struct Group *, int);
extern const struct Vec3 D_001CDF38;

void func_0D8578(struct Group *group, const struct Emission *emission, int active)
{
    struct Particle *particle;
    struct ParticleBuffer *buffer;
    struct Vec3 position;
    float weight;
    int emitted;

    if (!active || group->next == group)
        return;

    buffer = group->buffer;
    particle = &buffer->entries[buffer->start + buffer->count - 1];
    weight = particle->weight;
    position = particle->position;
    particle = (struct Particle *)func_0886B0((char *)&emitted, group, 1);
    if (!emitted)
        return;
    particle->weight = weight;
    particle->position = position;
    particle->direction = D_001CDF38;
    particle->first = 0.0f;
    particle->second = 0.0f;

    particle = (struct Particle *)func_0886B0((char *)&emitted, group, 1);
    if (!emitted)
        return;
    particle->weight = 1.0f;
    particle->position = emission->position;
    particle->direction = D_001CDF38;
    particle->first = 0.0f;
    particle->second = 0.0f;

    particle = (struct Particle *)func_0886B0((char *)&emitted, group, 1);
    if (!emitted)
        return;
    particle->weight = 1.0f;
    particle->position = emission->position;
    particle->direction = emission->direction;
    particle->first = emission->first;
    particle->second = emission->second + group->state->extra;
}
