/* RAC5 role
 * Symbol: func_182E40
 * Name: ResetParticle
 * Kind: descriptive
 * Subsystem: Effects / Falling marker
 * Confidence: high
 * Behavior: Gives a particle a random phase between 0 and 1 and a random
 *   unit normal, flips the normal upwards, and builds two axes perpendicular
 *   to it. When the normal is nearly vertical the front axis is a random
 *   horizontal direction; otherwise the side axis comes from the cross product
 *   with D_00206D88. It clears the state byte and stores the normal with its
 *   original vertical sign as the particle's direction.
 * Evidence: The three random values come from rand scaled by 2 to the power
 *   -31, and both axes are cross products of the stored vectors. The marker
 *   that owns the particles calls it for each of its 150 entries; what the
 *   direction is used for is still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x182E40; one complete USA placement
 */

/* LEVEL_05.REL:0x182E40 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    V3 side;
    V3 front;
    V3 normal;
    V3 direction;
    char pad30[0x10];
    float phase;
    unsigned char state;
} Particle;

extern V3 D_00206D88;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

#define RANDOM_SCALED(range) ((float)rand() * ((range) * 4.656612873077393e-10f))

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomUnit(V3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = RANDOM_SCALED(2.0f) - 1.0f;
    angle = RANDOM_SCALED(2.0f * 3.1415927f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void RandomFlatUnit(V3 *out)
{
    float angle = (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927f;

    out->x = cosf(angle);
    out->z = sinf(angle);
}

static __inline__ void Cross(V3 *out, V3 *a, V3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(V3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void CopyV3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_182E40(Particle *particle)
{
    V3 normal;
    float y;

    particle->phase = RANDOM_SCALED(1.0f) + 0.0f;
    RandomUnit(&particle->normal);
    y = particle->normal.y;
    if (y < 0.0f)
        particle->normal.y = -y;
    else
        particle->normal.y = y;
    if (y >= 0.99f) {
        RandomFlatUnit(&particle->front);
        particle->front.y = 0.0f;
        Cross(&particle->side, &particle->front, &particle->normal);
    } else {
        Cross(&particle->side, &D_00206D88, &particle->normal);
        Normalize(&particle->side);
        Cross(&particle->front, &particle->normal, &particle->side);
    }
    particle->state = 0;
    CopyV3(&normal, &particle->normal);
    CopyV3(&particle->direction, &normal);
    particle->direction.y = y;
}
