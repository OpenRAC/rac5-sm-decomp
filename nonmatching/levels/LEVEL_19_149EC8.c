/* USA LEVEL_19:0x149EC8. Adjusts the up axis against the course vectors
 * and rebuilds the orthogonal axis. The timestep cap is signed.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad[0x58];
    float *sub;
} Rec;

typedef struct {
    float gain, damping, cap;
} Spring;

extern void func_148208(Rec *, float *, float *);
extern float D_0019BEA4;
extern Spring D_001D4888;

static __inline__ int StepCount(void)
{
    int steps = (int)(D_0019BEA4 * 59.998802f);
    int cap = 2;
    int *selected = &steps;
    if (!(steps < cap))
        selected = &cap;
    return *selected;
}

static __inline__ void AdjustY(float *y, float *velocity, float goal)
{
    int steps = StepCount();
    float gain = D_001D4888.gain;
    float damping = D_001D4888.damping;
    float cap = D_001D4888.cap;

    if (steps > 0) {
        do {
            float value = (goal - *y) * gain - *velocity * damping;
            *velocity = value;
            if (value > cap)
                *velocity = cap;
            else if (value < -cap)
                *velocity = -cap;
            *y += *velocity;
        } while (--steps != 0);
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len2 < 2.384185791015625e-7f)) {
        float inv = 1.0f / __builtin_sqrtf(len2);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void func_149EC8(void *record)
{
    char *object = record;
    Vec3 *first = (Vec3 *)object;
    Vec3 *side = (Vec3 *)(object + 0x10);
    Vec3 *up = (Vec3 *)(object + 0x20);
    Rec **source = *(Rec ***)(object + 0x54);
    float *state = *(float **)(object + 0x58);
    float course[4];
    float direction[4];

    func_148208(*source, course, direction);
    up->x = course[0];
    up->z = course[2];
    if (0.0f < up->x * direction[0] + up->z * direction[2])
        AdjustY(&up->y, &state[2], course[1]);
    else
        AdjustY(&up->y, &state[2], 0.0f);

    Normalize(up);
    side->x = up->y * first->z - up->z * first->y;
    side->y = up->z * first->x - up->x * first->z;
    side->z = up->x * first->y - up->y * first->x;
    Normalize(side);
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_19 904/920 bytes, 178 differing words, first at +0x0.
 * Reopening condition
 * Recover the spring displacement expression and minimum lifetime near the
 * first norm and sqrtf fallback.
 */
