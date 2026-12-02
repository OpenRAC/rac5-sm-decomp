/* USA LEVEL_17.REL:0x0D8DE0.
 * Pinned -O2 -G0 SN link: 456/480 bytes, 97 differing words. First byte
 * differs at +0x10.
 * The three emission counts and the previous particle snapshot are
 * independent. Recover the original guard layout and fieldwise reloads
 * before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float age;
    Vec3 position;
    Vec3 velocity;
    float extra;
    float end;
} Particle;

typedef struct {
    char pad_00[8];
    Particle *entries;
    unsigned short first, count;
} ParticleBuffer;

typedef struct {
    char pad_00[0x14];
    float time;
} ParticleClock;

typedef struct Group {
    ParticleBuffer *buffer;
    struct Group *next;
    char pad_08[0xc];
    ParticleClock *clock;
} Group;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float extra;
    float end;
} ParticleSeed;

extern Vec3 D_001C01B8;
extern char *func_088C40(char *emitted, Group *group, int count);

void func_0D8DE0(Group *group, const ParticleSeed *seed, int bridge)
{
    Particle *particle;
    int previous_count, start_count, end_count;

    if (bridge && group->next != group) {
        ParticleBuffer *buffer = group->buffer;
        Particle *last = &buffer->entries[buffer->first + buffer->count - 1];
        float age = last->age;
        Vec3 position = last->position;

        particle = (Particle *)func_088C40((char *)&previous_count, group, 1);
        if (previous_count == 0)
            return;
        particle->age = age;
        particle->position.x = position.x;
        particle->position.y = position.y;
        particle->position.z = position.z;
        particle->velocity.x = D_001C01B8.x;
        particle->velocity.y = D_001C01B8.y;
        particle->velocity.z = D_001C01B8.z;
        particle->end = 0.0f;
        particle->extra = 0.0f;

        particle = (Particle *)func_088C40((char *)&start_count, group, 1);
        if (start_count == 0)
            return;
        particle->age = 1.0f;
        particle->position.x = seed->position.x;
        particle->position.y = seed->position.y;
        particle->position.z = seed->position.z;
        particle->velocity.x = D_001C01B8.x;
        particle->velocity.y = D_001C01B8.y;
        particle->velocity.z = D_001C01B8.z;
        particle->end = 0.0f;
        particle->extra = 0.0f;
    }

    particle = (Particle *)func_088C40((char *)&end_count, group, 1);
    if (end_count != 0) {
        ParticleClock *clock = group->clock;
        particle->age = 1.0f;
        particle->position.x = seed->position.x;
        particle->position.y = seed->position.y;
        particle->position.z = seed->position.z;
        particle->velocity.x = seed->velocity.x;
        particle->velocity.y = seed->velocity.y;
        particle->velocity.z = seed->velocity.z;
        particle->extra = seed->extra;
        particle->end = seed->end + clock->time;
    }
}
