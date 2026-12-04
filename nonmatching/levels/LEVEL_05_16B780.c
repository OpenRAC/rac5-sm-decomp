/* Local USA REL link with gnu-ee-trial-divpad emits 1264 of 1296 bytes.
 * The first difference is +0x8.
 * Revisit the separate step-count and velocity lifetimes on the three spring axes.
 */
/* Steps the actor's heading toward a point and returns the alignment. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 heading;
    float pad2C;
    Vec3 position;
} Actor;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_001DE61C;
extern const Vec3 D_00206D88;
extern float sqrtf(float);
extern void func_16BCE0(Actor *actor, Vec3 *velocity);
extern void func_16BD08(Actor *actor, Vec3 *velocity);

static __inline__ int *MinSteps(int *elapsed, int *limit)
{
    return *elapsed < *limit ? elapsed : limit;
}

static __inline__ void StepAxis(float *position, float *velocity, float target,
                                float stiffness, float damping, float limit, int steps)
{
    if (steps > 0) {
        do {
            float next = (target - *position) * stiffness - *velocity * damping;
            *velocity = next;
            if (limit < next)
                *velocity = limit;
            else if (next < -limit)
                *velocity = -limit;
            --steps;
            *position += *velocity;
        } while (steps != 0);
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float scale = 1.0f / sqrtf(squared);
        v->x *= scale;
        v->z *= scale;
        v->y *= scale;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

float func_16B780(Actor *actor, const Vec3 *target, const SpringSettings *settings)
{
    Vec3 direction, velocity, forward;
    int elapsedX, elapsedY, elapsedZ;
    int limitX = 2;
    int limitY = 2;
    int limitZ = 2;
    float scale;

    direction.x = target->x - actor->position.x;
    direction.y = target->y - actor->position.y;
    direction.z = target->z - actor->position.z;
    Normalize(&direction);
    func_16BCE0(actor, &velocity);

    elapsedX = (int)(D_001DE61C * 59.998802f);
    StepAxis(&actor->heading.x, &velocity.x, direction.x, settings->stiffness,
             settings->damping, settings->limit, *MinSteps(&elapsedX, &limitX));
    elapsedY = (int)(D_001DE61C * 59.998802f);
    StepAxis(&actor->heading.y, &velocity.y, direction.y, settings->stiffness,
             settings->damping, settings->limit, *MinSteps(&elapsedY, &limitY));
    elapsedZ = (int)(D_001DE61C * 59.998802f);
    StepAxis(&actor->heading.z, &velocity.z, direction.z, settings->stiffness,
             settings->damping, settings->limit, *MinSteps(&elapsedZ, &limitZ));
    func_16BD08(actor, &velocity);

    scale = 1.0f / sqrtf(actor->heading.x * actor->heading.x
                        + actor->heading.y * actor->heading.y
                        + actor->heading.z * actor->heading.z);
    forward.x = scale * actor->heading.x;
    forward.y = scale * actor->heading.y;
    forward.z = scale * actor->heading.z;
    Cross(&actor->right, &D_00206D88, &forward);
    Normalize(&actor->right);
    Cross(&actor->up, &forward, &actor->right);
    return forward.x * direction.x + forward.y * direction.y + forward.z * direction.z;
}
