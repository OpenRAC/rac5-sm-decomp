/* RAC5 role
 * Symbol: func_189CC8
 * Name: EmitOrientedParticle
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Takes a new particle from the emitter at +0x118 of the object.
 *   The unit vector from the given point to the object vector at +0x8C becomes
 *   the particle direction, or that vector itself when the difference is too
 *   short, and func_1335B0 derives two perpendicular axes. The direction is
 *   scaled by the first value, the two axes by the negated dot product of the
 *   point and the vector times that value, and the position is the vector at
 *   +0x98 plus the one at +0x8C times the second value.
 * Evidence: func_1923B0 is the accepted source that starts one particle and
 *   returns its record, and func_1335B0 is the accepted builder of two
 *   perpendicular unit vectors. The meaning of the point and of the two float
 *   values is not shown in this body.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x189CC8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x189CC8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    Vec3 right;
    Vec3 up;
    Vec3 normal;
    Vec3 position;
} Particle;

typedef struct {
    char pad_00[0x80];
    Vec3 axis;
    Vec3 velocity;
    Vec3 position;
    char pad_A4[0x74];
    char emitter[1];
} Object;

extern float sqrtf(float x);
extern Particle *func_1923B0(char *emitter);
extern void func_1335B0(Vec3 *out1, Vec3 *out2, Vec3 *v, Vec3 *u);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale3(Vec3 *v, float s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ void Normalize3Or(Vec3 *v, const Vec3 *fallback)
{
    float length;
    float scale;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 2.384185791015625e-07f) {
        Copy3(v, fallback);
    } else {
        length = sqrtf(length);
        scale = 1.0f / length;
        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

void func_189CC8(Object *object, float size, int unused, Vec3 *point, float time)
{
    Particle *particle;
    Vec3 direction;
    float distance;

    particle = func_1923B0(object->emitter);
    if (particle != 0) {
        Sub3(&direction, &object->velocity, point);
        Normalize3Or(&direction, &object->velocity);
        func_1335B0(&particle->right, &particle->up, &direction, &object->axis);
        Copy3(&particle->normal, &direction);
        distance = -Dot3(point, &object->velocity);
        Scale3(&particle->normal, size);
        distance = distance * size;
        Scale3(&particle->right, distance);
        Scale3(&particle->up, distance);
        AddScaled(&particle->position, &object->position, &object->velocity, time);
    }
}
