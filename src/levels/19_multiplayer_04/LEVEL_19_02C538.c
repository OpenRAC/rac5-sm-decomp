/* RAC5 role
 * Symbol: func_02C538
 * Name: PredictParticleContact
 * Kind: descriptive
 * Subsystem: Particles / Ballistic collision
 * Confidence: high
 * Behavior: Looks ahead for the next collision of a ballistic particle. From
 *   the elapsed time it computes the start position and velocity under
 *   gravity, limits the travel time by a maximum horizontal distance and by
 *   the time of a given fall, and sweeps a sphere along the arc with
 *   func_01F390. On a hit it stores the normal from the contact point to the
 *   sphere centre (or the fallback vector), the time left before contact and
 *   flag 0x10. Without a hit it sets flag 1 when the whole duration was
 *   tested, otherwise it clears flag 8 and stores how far the test went.
 * Evidence: func_01F390 is the swept-sphere test and receives the start,
 *   velocity, acceleration, two filters, radius and duration built here. The
 *   caller LEVEL_01:0x02F108 moves the particles and requests this test for
 *   those with flag 8. The meaning of the settings fields at 0x34 to 0x50 is
 *   inferred from their use.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x02C538; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x02C538 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char flags;
    char pad_01[3];
    Vec3 velocity;
    char pad_10[0x14];
    float elapsed;
    Vec3 normal;
    float remaining;
} Body;

typedef struct {
    float acceleration;
    char pad_04[0x30];
    float p34;
    float p38;
    char pad_3C[4];
    int p40;
    int p44;
    float p48;
    float p4C;
    float p50;
} Motion;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_01F390(float *hit_time, Vec3 *hit_point, const Vec3 *fallback, const Vec3 *start,
                       const Vec3 *velocity, const Vec3 *acceleration, int include, int exclude,
                       float radius, float duration);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float InverseSqrt(float x)
{
    float root = sqrtf(x);

    return 1.0f / root;
}

static inline float Positive(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void PositionAt(Vec3 *out, const Vec3 *p, const Vec3 *v, float a, float t)
{
    Set(out, p->x + v->x * t, p->y + v->y * t + a * 0.5f * t * t, p->z + v->z * t);
}

static inline void VelocityAt(Vec3 *out, const Vec3 *v, float a, float t)
{
    Set(out, v->x, v->y + a * t, v->z);
}

static inline float LengthSquaredXZ(const Vec3 *v)
{
    float z = v->z;

    return v->x * v->x + z * z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len < 2.384185791015625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return;
    }
    len = Sqrt(len);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

void func_02C538(Body *body, const Vec3 *position, const Vec3 *fallback, Motion *motion, float radius, float duration)
{
    Vec3 start;
    Vec3 velocity;
    Vec3 acceleration;
    Vec3 hit_point;
    float hit_time;
    const Vec3 *v = &body->velocity;
    float gravity = motion->acceleration;
    float lead = Positive(body->elapsed);
    float travel = duration - lead;
    float remaining = travel;
    float horizontal = LengthSquaredXZ(v);
    float fall;
    float root;

    start.x = position->x + v->x * lead;
    start.y = position->y + v->y * lead + gravity * 0.5f * lead * lead;
    start.z = position->z + v->z * lead;
    fall = v->y + gravity * lead;
    velocity.x = v->x;
    velocity.y = fall;
    velocity.z = v->z;
    if (motion->p48 < travel * travel * horizontal)
        travel = motion->p38 * InverseSqrt(horizontal);
    root = (fall + Sqrt(fall * fall - gravity * motion->p4C)) * motion->p50;
    if (root < travel)
        travel = root;
    Set(&acceleration, 0.0f, gravity, 0.0f);
    if (func_01F390(&hit_time, &hit_point, fallback, &start, &velocity, &acceleration, motion->p40, motion->p44,
                    radius, travel)) {
        Vec3 reached;
        Vec3 delta;
        float left;

        reached.y = start.y + velocity.y * hit_time + gravity * 0.5f * hit_time * hit_time;
        reached.x = start.x + velocity.x * hit_time;
        reached.z = start.z + velocity.z * hit_time;
        Sub(&delta, &reached, &hit_point);
        NormalizeOr(&body->normal, &delta, fallback);
        left = lead + hit_time - motion->p34;
        body->flags |= 0x10;
        body->remaining = Positive(left);
    } else if (travel == remaining) {
        body->flags |= 1;
    } else {
        body->elapsed = lead + travel;
        body->flags &= ~8;
    }
}
