/* RAC5 role
 * Symbol: func_0D3678
 * Name: UpdateGroundQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. It lowers the alpha of
 *   every particle by its fade step. A particle without alpha left is removed:
 *   the first one by moving the start of the batch, any other one by copying
 *   the last particle over it. The others move by their velocity, have the
 *   horizontal velocity scaled by a drag factor, turn by a stored sine and
 *   cosine and grow by a fixed step. The first index and the count of the
 *   batch are stored again.
 * Evidence: The accepted LEVEL_01:0x10B8A8 registers this address with the
 *   draw callback at 0x10B0D0 for records of 64 bytes; no direct call exists.
 *   The draw callback reads the same size, alpha, cosine and sine fields.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D3678, LEVEL_21.REL + 0x0D3678; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D3678 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float alpha;
    float fade;
    float cosine;
    float sine;
    float spin_sine;
    float spin_cosine;
    float growth;
    float drag;
    char pad_3C[0x04];
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

static inline void Add(Vec3 *v, const Vec3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static inline void ScaleFlat(Vec3 *v, float factor)
{
    v->x *= factor;
    v->z *= factor;
}

static inline void Turn(Particle *particle)
{
    float cosine = particle->cosine;
    float sine = particle->sine;
    float spin_sine = particle->spin_sine;
    float spin_cosine = particle->spin_cosine;

    particle->cosine = spin_cosine * cosine - spin_sine * sine;
    particle->sine = spin_cosine * sine + spin_sine * cosine;
}

void func_0D3678(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            particle->alpha -= particle->fade;
            if (particle->alpha <= 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                Add(&particle->position, &particle->velocity);
                ScaleFlat(&particle->velocity, particle->drag);
                Turn(particle);
                particle->size += particle->growth;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
