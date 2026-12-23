/* RAC5 role
 * Symbol: func_108F58
 * Name: UpdateDelayedParticleBatches
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Walks a ring of particle batches and updates the records of each
 *   one. A particle with a start delay only counts that delay down. Otherwise
 *   its life drops by one; at zero the first record is skipped and any other
 *   one is replaced by the last record of the batch. A living particle moves
 *   by its velocity, is pulled down and damped, with damping on the vertical
 *   axis only while it rises, and turns by a stored rotation and angle step.
 *   The first index and the count of the batch are written back.
 * Evidence: The records are 80 bytes long, the batch links lead back to the
 *   list head given as argument, and the rotation uses a stored sine and
 *   cosine pair. No reference to the function was found in the module, so the
 *   effect that owns the list is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x108F58, LEVEL_02.REL + 0x10F108,
 *   LEVEL_03.REL + 0x1077F0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x108F58 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float angle;
    float gravity;
    float life;
    char pad_24[0x08];
    Vec2 axis;
    float sine;
    float cosine;
    float angle_step;
    char pad_40[0x04];
    float drag;
    float delay;
    char pad_4C[0x04];
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

static inline void Accumulate(Vec3 *v, const Vec3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static inline void Rotate(Particle *particle)
{
    float sine = particle->sine;
    float cosine = particle->cosine;
    float x = particle->axis.x;
    float y = particle->axis.y;

    particle->axis.x = cosine * x - sine * y;
    particle->axis.y = cosine * y + sine * x;
}

static inline void Move(Particle *particle)
{
    Accumulate(&particle->position, &particle->velocity);
    particle->velocity.y -= particle->gravity;
    particle->velocity.x *= particle->drag;
    particle->velocity.z *= particle->drag;
    if (particle->velocity.y > 0.0f) {
        particle->velocity.y *= particle->drag;
    }
    Rotate(particle);
    particle->angle += particle->angle_step;
}

void func_108F58(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            if (particle->delay != 0.0f) {
                particle->delay -= 1.0f;
                if (!(particle->delay <= 0.0f)) {
                    goto next;
                }
                particle->delay = 0.0f;
            }
            particle->life -= 1.0f;
            if (particle->life <= 0.0f) {
                if (particle == first) {
                    first++;
                } else {
                    *particle = *--end;
                    continue;
                }
            } else {
                Move(particle);
            }
        next:
            particle++;
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
