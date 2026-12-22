/* RAC5 role
 * Symbol: func_1608F8
 * Name: EmitParticlesAlongSegment
 * Kind: descriptive
 * Subsystem: Particles / Trails
 * Confidence: medium
 * Behavior: Walks along a segment from a start fraction in fixed steps and
 *   emits the wanted number of particles in batches. Each particle gets an age
 *   value that falls from one step to the next, a color, its type, and a
 *   velocity against the interpolated direction with the speed of the type;
 *   when the interpolated direction is almost zero the end direction is used
 *   unscaled in length. It stops when no particle can be emitted.
 * Evidence: func_088C08 returns a run of particle records and writes how
 *   many were given; type fields 0x10 and 0x20 are read as speed and age step
 *   factor. The interpolated position is computed but not stored in the
 *   particles, and the meaning of the fourth argument is inferred from its
 *   slot.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1608F8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1608F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    float speed;
    char pad_14[0xC];
    float density;
} EmitterType;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 start_direction;
    Vec3 end_direction;
    EmitterType *type;
} Segment;

typedef struct {
    float age;
    Vec3 velocity;
    int color;
    EmitterType *type;
} Particle;

extern Particle *func_088C08(int *count, int pool, int wanted);
extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void ScaleLeft(Vec3 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ unsigned char SetLength(Vec3 *out, const Vec3 *in, float length)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (square < 2.3841858e-07f)
        return 0;
    scale = length / sqrtf(square);
    ScaleLeft(out, scale, in);
    return 1;
}

void func_1608F8(float t, float step, int pool, Segment *segment, int color, int wanted)
{
    Vec3 start;
    Vec3 end;
    Vec3 delta;
    Vec3 turn;
    Vec3 delta_step;
    Vec3 turn_step;
    Vec3 position;
    Vec3 direction;
    int count;
    EmitterType *type = segment->type;
    float speed = type->speed;
    float age_step = step * type->density;
    float age = 1.0f - t * type->density;
    Particle *particle;
    Particle *first;
    Particle *last;

    Copy(&start, &segment->start);
    Copy(&end, &segment->end);
    Subtract(&delta, &end, &start);
    Subtract(&turn, &segment->end_direction, &segment->start_direction);
    ScaleLeft(&delta_step, step, &delta);
    ScaleLeft(&turn_step, step, &turn);
    AddScaled(&position, &start, &delta, t);
    AddScaled(&direction, &segment->start_direction, &turn, t);
    while (wanted > 0) {
        first = func_088C08(&count, pool, wanted);
        if (count == 0)
            break;
        particle = first;
        last = particle + count;
        do {
            if (!SetLength(&particle->velocity, &direction, -speed))
                ScaleLeft(&particle->velocity, -speed, &segment->end_direction);
            particle->age = age;
            particle->type = type;
            particle->color = color;
            age -= age_step;
            Add(&position, &position, &delta_step);
            Add(&direction, &direction, &turn_step);
            particle++;
        } while (particle != last);
        wanted -= count;
    }
}
