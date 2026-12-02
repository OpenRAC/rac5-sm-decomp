/* USA LEVEL_16.REL:0x0D9EB8.
 * pinned/gnu-ee-trial, 472/480 linked bytes, 89 differing words, first at +0x10.
 * Three conditional particle emissions precede the verified return.
 * Recover the first position-copy scheduling and account for the following
 * 56 nonzero unowned bytes before integration.
 */
typedef struct {
    float time;
    float position[3];
    float direction[3];
    float age;
    float phase;
} Particle;

typedef struct {
    char pad00[8];
    Particle *particles;
    unsigned short count;
    unsigned short first;
} ParticleRange;

typedef struct Phase {
    char pad00[0x14];
    float offset;
} Phase;

typedef struct Group {
    ParticleRange *range;
    struct Group *next;
    char pad08[0x0C];
    Phase *phase;
} Group;

typedef struct {
    float position[3];
    float direction[3];
    float age;
    float phase;
} Spawn;

extern const float D_001CCD38[3];
extern Particle *func_088200(int *count, Group *group, int count_requested);

static __inline__ void copy_vector(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

void func_0D9EB8(Group *group, const Spawn *spawn, int emit)
{
    int emitted_first;
    int emitted_second;
    int emitted_third;
    Particle *particle;
    float time;
    float last_position[3];
    ParticleRange *range;

    if (emit == 0 || group->next == group)
        return;

    range = group->range;
    time = range->particles[range->first + range->count - 1].time;
    copy_vector(last_position,
                range->particles[range->first + range->count - 1].position);

    particle = func_088200(&emitted_first, group, 1);
    if (emitted_first == 0)
        return;
    particle->time = time;
    copy_vector(particle->position, last_position);
    copy_vector(particle->direction, D_001CCD38);
    particle->phase = 0.0f;
    particle->age = 0.0f;

    particle = func_088200(&emitted_second, group, 1);
    if (emitted_second == 0)
        return;
    particle->time = 1.0f;
    copy_vector(particle->position, spawn->position);
    copy_vector(particle->direction, D_001CCD38);
    particle->phase = 0.0f;
    particle->age = 0.0f;

    particle = func_088200(&emitted_third, group, 1);
    if (emitted_third == 0)
        return;
    particle->time = 1.0f;
    copy_vector(particle->position, spawn->position);
    copy_vector(particle->direction, spawn->direction);
    particle->age = spawn->age;
    particle->phase = spawn->phase + group->phase->offset;
}
