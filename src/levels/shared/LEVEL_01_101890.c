/* RAC5 role
 * Symbol: func_101890
 * Name: UpdateParticleBatches
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Walks a ring of particle batches and updates the records of each
 *   one. A particle with a negative time is removed: the first record is
 *   skipped, any other one is replaced by the last record of the batch. Every
 *   other particle loses one time step, has its velocity damped and pulled
 *   down, moves by its velocity and turns its two-component axis by a stored
 *   rotation. The first index and the count of the batch are written back.
 * Evidence: The records are 76 bytes long, the batch links lead back to the
 *   list head given as argument, and the rotation uses a stored cosine and
 *   sine pair. No reference to the function was found in the module, so the
 *   effect that owns the list is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x101890, LEVEL_02.REL + 0x107A40,
 *   LEVEL_03.REL + 0x100128 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x101890 */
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
    float time;
    float time_step;
    Vec3 position;
    Vec3 velocity;
    char pad_20[0x04];
    float gravity;
    char pad_28[0x08];
    Vec2 axis;
    Vec2 turn;
    char pad_40[0x04];
    float drag;
    float lift;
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

static inline void Damp(Vec3 *v, float drag, float lift, float gravity)
{
    v->x *= drag;
    v->z *= drag;
    v->y = v->y * lift - gravity;
}

static inline void Rotate(Particle *particle)
{
    float sine = particle->turn.y;
    float cosine = particle->turn.x;
    float x = particle->axis.x;
    float y = particle->axis.y;

    particle->axis.x = cosine * x - sine * y;
    particle->axis.y = cosine * y + sine * x;
}

static inline void Move(Particle *particle)
{
    particle->time -= particle->time_step;
    Damp(&particle->velocity, particle->drag, particle->lift, particle->gravity);
    Accumulate(&particle->position, &particle->velocity);
    Rotate(particle);
}

void func_101890(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            if (particle->time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                Move(particle);
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
