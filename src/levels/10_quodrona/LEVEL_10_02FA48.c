/* RAC5 role
 * Symbol: func_02FA48
 * Name: UpdateFollowerRadius
 * Kind: descriptive
 * Subsystem: Camera / Follow ring
 * Confidence: medium
 * Behavior: Moves the radius of a follower toward a target radius with a
 *   damped spring. One or two steps run, from the frame time times 60. The
 *   speed is limited in both directions. With flag 0x40 and a target above
 *   1/30, the target grows with the distance while the follower lies between
 *   the ring radius plus 0.15 and one unit further out; in every other case
 *   the plain target is used.
 * Evidence: D_001F829C is the frame time in seconds. The third argument
 *   holds stiffness, damping, speed limit and target at +0, +4, +8 and +0x18.
 *   The names follow the arithmetic; the caller is not described yet.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x02FA48; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x02FA48 */
typedef struct Follower {
    float x;
    float z;
    char pad_08[0x14];
    float radius;
    float speed;
} Follower;

typedef struct Tuning {
    float stiff;
    float damp;
    float limit;
    char pad_0C[0xC];
    float target;
} Tuning;

extern float D_001F829C;
extern float sqrtf(float x);

static __inline__ int *MinPtr(int *a, int *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ int Steps(void)
{
    int n = (int)(D_001F829C * 59.998802f);
    int max = 2;

    return *MinPtr(&n, &max);
}

static __inline__ void Spring(float *pos, float *vel, float target, float stiff, float damp, float limit)
{
    int n = Steps();
    int i;

    for (i = 0; i < n; i++) {
        *vel = (target - *pos) * stiff - *vel * damp;
        if (*vel > limit) {
            *vel = limit;
        } else if (*vel < -limit) {
            *vel = -limit;
        }
        *pos += *vel;
    }
}

static __inline__ float DistSq(const Follower *p, const float *c)
{
    float dx = p->x - c[0];
    float dz = p->z - c[2];

    return dx * dx + dz * dz;
}

void func_02FA48(Follower *p, float *c, Tuning *k, unsigned int flags)
{
    if ((flags & 0x40) != 0 && k->target > 0.033333335f) {
        float inner = p->radius + 0.15f;
        float outer = inner + 1.0f;
        float d2 = DistSq(p, c);

        if (d2 > inner * inner && d2 < outer * outer) {
            float t = sqrtf(d2) - inner;

            Spring(&p->radius, &p->speed, (k->target - 0.033333335f) * t + 0.033333335f, k->stiff, k->damp, k->limit);
        } else {
            Spring(&p->radius, &p->speed, k->target, k->stiff, k->damp, k->limit);
        }
    } else {
        Spring(&p->radius, &p->speed, k->target, k->stiff, k->damp, k->limit);
    }
}
