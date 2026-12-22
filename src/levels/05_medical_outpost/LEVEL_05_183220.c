/* RAC5 role
 * Symbol: func_183220
 * Name: StartRandomParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Starts one particle. It draws a phase between 0 and 1, a random
 *   unit direction for the velocity, and builds the two remaining axes: from a
 *   random horizontal up vector when the velocity points almost straight up,
 *   otherwise from the constant vector D_00206D88 with a normalization. It
 *   clears the state byte and stores the given start position as the previous
 *   position.
 * Evidence: The direction comes from a random height in -1..1 and a random
 *   angle in -pi..pi, and both branches use cross products. That D_00206D88 is
 *   a world up vector is inferred from this use; the effect that owns the
 *   particle is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x183220; one complete USA placement
 */

/* LEVEL_05.REL:0x183220 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 velocity;
    Vec3 previous;
    char pad30[0x10];
    float phase;
    unsigned char state;
} Particle;

extern const Vec3 D_00206D88;

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 2.384185791015625e-7f)) {
        float length = sqrtf(length2);

        length = 1.0f / length;
        Scale(v, v, length);
    }
}

static __inline__ float Complement(float c)
{
    float square = 1.0f - c * c;

    return sqrtf(square);
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float s;
    float r;

    v->z = (float)rand() * (2.0f / 2147483648.0f) - 1.0f;
    angle = (float)rand() * (6.2831854820251465f / 2147483648.0f) - 3.1415927410125732f;
    c = cosf(angle);
    s = Complement(c);
    if (angle < 0.0f)
        s = -s;
    r = Complement(v->z);
    v->x = c * r;
    v->y = s * r;
}

static __inline__ void RandomHorizontal(Vec3 *v)
{
    float angle = (float)rand() * (1.0f / 2147483648.0f);

    angle = angle + angle;
    angle = angle * 3.1415927410125732f;
    v->x = cosf(angle);
    v->z = sinf(angle);
}

void func_183220(Particle *p, const Vec3 *position)
{
    Vec3 direction;

    p->phase = (float)rand() * (1.0f / 2147483648.0f) + 0.0f;
    RandomDirection(&p->velocity);
    if (p->velocity.y >= 0.99f) {
        RandomHorizontal(&p->up);
        p->up.y = 0.0f;
        Cross(&p->side, &p->up, &p->velocity);
    } else {
        Cross(&p->side, &D_00206D88, &p->velocity);
        Normalize(&p->side);
        Cross(&p->up, &p->velocity, &p->side);
    }
    p->state = 0;
    Copy(&direction, &p->velocity);
    Copy(&p->previous, position);
}
