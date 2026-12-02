/*
 * 860 of 880 bytes, 213 differing words from +0x04 at the representative placement.
 * Reopen with the normalized velocity loop, checking the named sqrtf relocation and the collision-query output layout together.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x3f];
    unsigned char material;
} Class;

typedef struct {
    unsigned char reserved_00[0x40];
    Class *class;
} Actor;

typedef struct {
    Vec3 normal;
    unsigned int flags;
    Actor *actor;
    int kind;
} Hit;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    unsigned char reserved_20[8];
    float gravity;
    unsigned char reserved_2c[4];
    void *emitter;
} Particle;

typedef struct ParticlePage {
    struct ParticlePage *prev;
    struct ParticlePage *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} ParticlePage;

extern float sqrtf(float value);
extern int func_020CE0(float *extent, Hit *hit, const Vec3 *position, const Vec3 *direction,
                        int mask, int flags, int filter, float length);
extern void func_1E0830(void *emitter, Vec3 *point, Hit *hit);

void func_1E0B80(ParticlePage *head)
{
    ParticlePage *page;

    for (page = head->next; page != head; page = page->next) {
        Particle *first = page->particles + page->start;
        Particle *end = first + page->count;
        Particle *particle = first;

        do {
            int remove = 0;

            if (particle->life < 0.0f) {
                remove = 1;
            } else {
                float vx = particle->velocity.x;
                float vy = particle->velocity.y - particle->gravity;
                float vz = particle->velocity.z;
                float x = particle->position.x + vx;
                float y = particle->position.y + vy;
                float z = particle->position.z + vz;
                float length;
                float inverse;
                float extent;
                Vec3 direction;
                Hit hit;

                particle->life -= particle->decay;
                hit.kind = 0;
                length = sqrtf(particle->velocity.x * particle->velocity.x +
                               particle->velocity.y * particle->velocity.y +
                               particle->velocity.z * particle->velocity.z);
                inverse = 1.0f / length;
                direction.x = inverse * particle->velocity.x;
                direction.y = inverse * particle->velocity.y;
                direction.z = inverse * particle->velocity.z;

                if (func_020CE0(&extent, &hit, &particle->position, &direction,
                                0x28, 0, 0, length)) {
                    if (hit.kind != 2 || hit.actor->class->material == 5 ||
                        hit.actor->class->material == 4 || hit.actor->class->material == 6) {
                        Vec3 point;

                        point.x = particle->position.x + direction.x * extent;
                        point.y = particle->position.y + direction.y * extent;
                        point.z = particle->position.z + direction.z * extent;
                        point.x += hit.normal.x * 0.02f;
                        point.y += hit.normal.y * 0.02f;
                        point.z += hit.normal.z * 0.02f;
                        func_1E0830(particle->emitter, &point, &hit);
                        remove = 1;
                    }
                }
                if (!remove) {
                    particle->velocity.x = vx;
                    particle->velocity.z = vz;
                    particle->velocity.y = vy;
                    particle->position.x = x;
                    particle->position.z = z;
                    particle->position.y = y;
                }
            }
            if (remove) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                particle++;
            }
        } while (particle != end);

        page->count = end - first;
        page->start = first - page->particles;
    }
}
