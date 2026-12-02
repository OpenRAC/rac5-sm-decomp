/* LEVEL_18.REL:0x0D7C78, 480-byte body.
 * Preserves the optional previous-particle copy, all three allocation checks, and the final delay adjustment.
 * pinned links 456 bytes with 117 differing words,
 * beginning at +0x0.
 * Recover the aggregate copy and reload lifetimes across the particle allocation calls.
 */
struct Vector {
    float x, y, z;
};

struct Particle {
    float life;
    struct Vector position;
    struct Vector velocity;
    float age;
    float delay;
};

struct ParticleType {
    char pad00[8];
    struct Particle *particles;
    unsigned short count;
    unsigned short first;
};

struct Group {
    struct ParticleType *type;
    struct Group *next;
    char pad08[0x0c];
    struct Particle *params;
};

struct Spawn {
    struct Vector position;
    struct Vector velocity;
    float age;
    float delay;
};

extern const struct Vector D_001CE2B8;
extern struct Particle *func_087B48(int *, struct Group *, int);

void func_0D7C78(struct Group *group, const struct Spawn *spawn, int duplicate_last)
{
    struct Particle *particle;
    int duplicated, inserted, emitted;

    if (duplicate_last && group->next != group) {
        struct Particle *last = &group->type->particles[
            group->type->first + group->type->count - 1];
        float life = last->life;
        struct Vector previous = last->position;

        particle = func_087B48(&duplicated, group, 1);
        if (duplicated == 0)
            return;
        particle->life = life;
        particle->position = previous;
        particle->velocity = D_001CE2B8;
        particle->delay = 0.0f;
        particle->age = 0.0f;

        particle = func_087B48(&inserted, group, 1);
        if (inserted == 0)
            return;
        particle->life = 1.0f;
        particle->position = spawn->position;
        particle->velocity = D_001CE2B8;
        particle->delay = 0.0f;
        particle->age = 0.0f;
    }

    particle = func_087B48(&emitted, group, 1);
    if (emitted != 0) {
        particle->life = 1.0f;
        particle->position = spawn->position;
        particle->velocity = spawn->velocity;
        particle->age = spawn->age;
        particle->delay = spawn->delay + group->params->velocity.y;
    }
}
