/* RAC5 role
 * Symbol: func_1B0FB8
 * Name: UpdateRotatedSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Update callback of an effect with rotated sprites. It adds the
 *   rate of each particle to its time, stops the time at 1 and moves the
 *   position by the vector at 0x0C. Particles whose time has reached 1 are
 *   removed, and the first index and count of the batch are stored.
 * Evidence: No direct call exists: LEVEL_01:0x1B1DC8 registers this address
 *   together with the vertex callback LEVEL_01:0x1B1148 and a record size of
 *   60 bytes. That callback reads the value at 0x10, which is the second part
 *   of the vector here, as a glow size, so the meaning of the vector is not
 *   certain.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B0FB8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1B0FB8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    unsigned int glow_color;
    unsigned int color;
    float time;
    float rate;
    float angle;
    char pad_2C[4];
    float start_size;
    float end_size;
    int alpha;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
} Batch;

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Advance(float *value, float step, float limit)
{
    *value += step;
    if (*value > limit) {
        *value = limit;
    }
}

void func_1B0FB8(Batch *list)
{
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *first = batch->records + batch->first;
        Particle *particle = first;
        Particle *end = particle + batch->count;

        float full = 1.0f;

        do {
            if (particle->time >= full) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    end--;
                    *particle = *end;
                }
            } else {
                Advance(&particle->time, particle->rate, 1.0f);
                Add(&particle->position, &particle->position, &particle->velocity);
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->records;
    }
}
