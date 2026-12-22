/* RAC5 role
 * Symbol: func_013B10
 * Name: SteerHeadingWithSpring
 * Kind: descriptive
 * Subsystem: Actor movement / Steering
 * Confidence: high
 * Behavior: Turns a heading vector toward a target direction. When their dot
 *   product is below -0.7 or within 0.01 of it, the heading is rotated by
 *   about 0.25 radians. Otherwise the x and z parts each run one or two damped
 *   spring steps, with speed limited to k[2], and the heading is made flat and
 *   normalised again. Last, it stores the horizontal perpendicular of the
 *   heading in the first vector.
 * Evidence: func_135448 builds a rotation from an angle and applies it to a
 *   vector. The step count is the frame time D_00237E1C times 60, limited to
 *   2. The accepted sister at LEVEL_16:0x013260 has the same spring without
 *   the turn-around test.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x013B10; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x013B10 */
extern float fabsf(float x);
extern float sqrtf(float x);
extern float D_00237E1C;
extern void func_135448(void *a, void *b, float angle);

typedef struct { float x, y, z; } Vec3;

typedef struct Head {
    float x;
    float y;
    float z;
    float pad_0C[5];
    float ax;
    float ay;
    float az;
} Head;

static __inline__ int *MinP(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void Spring(float *pos, float *vel, float target, float k0, float k1, float limit, int steps)
{
    float acc;

    if (steps > 0) {
        do {
            acc = (target - *pos) * k0 - *vel * k1;
            *vel = acc;
            if (limit < acc) {
                *vel = limit;
            } else if (acc < -limit) {
                *vel = -limit;
            }
            steps--;
            *pos = *pos + *vel;
        } while (steps != 0);
    }
}

static __inline__ void Norm2(float *v)
{
    float len;

    len = v[0] * v[0] + v[2] * v[2];
    if (len < 2.3841858e-07f) {
        return;
    }
    len = 1.0f / sqrtf(len);
    v[0] = len * v[0];
    v[2] = len * v[2];
}

static __inline__ int Near(float a, float b)
{
    return fabsf(a - b) <= 0.01f;
}

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, float *k)
{
    int n;
    int two;

    two = 2;
    n = (int)(D_00237E1C * 59.998802f);
    Spring(pos, vel, target, k[0], k[1], k[2], *MinP(&n, &two));
}

void func_013B10(Head *h, float *vx, float *vz, float *target, float *k)
{
    float dot;

    dot = Dot3((Vec3 *)&h->ax, (Vec3 *)target);
    if (dot < -0.7f || (Near(dot, -0.7f) & 0xFF) != 0) {
        func_135448(&h->ax, &h->ax, 0.25132742f);
    } else {
        StepSpring(&h->ax, vx, target[0], k);
        *(float *)((char *)h + 0x24) = 0.0f;
        StepSpring(&h->az, vz, target[2], k);
        Norm2(&h->ax);
    }
    h->y = 0.0f;
    h->x = h->az;
    h->z = -h->ax;
}
