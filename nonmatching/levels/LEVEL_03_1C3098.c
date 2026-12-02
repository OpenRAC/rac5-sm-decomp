/* USA LEVEL_03.REL:1C3098. Updates a follower's pose, motion smoothing, and animation state.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_03.REL:1C3098: 1052/1132 linked bytes,
 * 279 differing words, first difference +0x4.
 * LEVEL_22.REL:134EB8: 1052/1132 linked bytes,
 * 279 differing words, first difference +0x4.
 * LEVEL_23.REL:191AE0: 1052/1132 linked bytes,
 * 279 differing words, first difference +0x4.
 * Reopen when the following can be tested. Identify independent readers of
 * the oscillator and fallback vector, then recover the original vector
 * utility expansion.
 */

typedef struct {
    float x, y, z;
} Vec3;

struct Motion {
    Vec3 velocity;
    Vec3 direction;
    char pad18[0x18];
    float rate, goal, acceleration;
    char pad3c[0xc];
    Vec3 target;
    char pad54[0x38];
    Vec3 axis;
    char pad98[0x30];
    float speed;
    char padcc[0x39];
    unsigned char mode;
};

struct Obj {
    Vec3 forward;
    char pad0c[0x24];
    Vec3 position;
    char pad3c[0x18];
    void *path;
    struct Motion *motion;
};

extern Vec3 D_00230D58;
extern float D_0020791C;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_1C2EC8(char *o, unsigned int state);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_1C3098(struct Obj *o)
{
    struct Motion *m = o->motion;
    Vec3 diff, projected, before;
    float scale, length2;
    int steps, cap;
    const int *count;

    if (o->path == 0 || m == 0)
        return;
    diff.x = m->target.x - o->position.x;
    diff.y = m->target.y - o->position.y;
    diff.z = m->target.z - o->position.z;
    scale = Dot(&m->axis, &diff) / Dot(&m->axis, &m->axis);
    projected.x = scale * m->axis.x;
    projected.y = scale * m->axis.y;
    projected.z = scale * m->axis.z;
    if (m->mode == 0 || (m->mode == 1 && 0.0f <= Dot(&projected, &m->axis))) {
        m->direction.x = diff.x - projected.x;
        m->direction.y = diff.y - projected.y;
        m->direction.z = diff.z - projected.z;
    } else {
        m->direction = diff;
    }
    if (fabsf(m->direction.x - D_00230D58.x) <= 1e-5f &&
        fabsf(m->direction.y - D_00230D58.y) <= 1e-5f &&
        fabsf(m->direction.z - D_00230D58.z) <= 1e-5f)
        m->direction = o->forward;
    length2 = Dot(&m->direction, &m->direction);
    if (!(length2 < 2.384185791015625e-7f)) {
        float inv = 1.0f / sqrtf(length2);
        m->direction.x *= inv;
        m->direction.y *= inv;
        m->direction.z *= inv;
    }
    if (m->mode == 1 || m->mode == 2)
        m->goal = 0.0888889f;
    else if (m->mode == 0)
        m->goal = 0.06666667f;

    cap = 2;
    steps = (int)(D_0020791C * 59.998802f);
    count = &steps;
    if (1 < steps)
        count = &cap;
    for (steps = *count; steps > 0; steps--) {
        m->acceleration = (m->goal - m->rate) * 0.05f - m->acceleration * 0.2f;
        if (10000.0f < m->acceleration)
            m->acceleration = 10000.0f;
        else if (m->acceleration < -10000.0f)
            m->acceleration = -10000.0f;
        m->rate += m->acceleration;
    }
    before = m->velocity;
    length2 = Dot(&before, &before);
    scale = sqrtf(length2);
    func_1C2EC8((char *)o, 0);
    m->speed = scale;
}
