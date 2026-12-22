/* RAC5 role
 * Symbol: func_02EC28
 * Name: FollowCorridorPath
 * Kind: descriptive
 * Subsystem: Actor movement / Path following
 * Confidence: high
 * Behavior: Moves an actor one frame along a corridor made of two point
 *   lists. It eases the speed towards the wanted speed, lower when the goal is
 *   near and the caller asks for it, steps the actor along its heading,
 *   updates the index of the current segment, turns the actor towards the aim
 *   point, slides it along obstacles and keeps it between the corridor sides.
 *   When the last segment is reached and the aim point is within one step it
 *   places the actor on the goal and returns 0, otherwise it returns 1.
 * Evidence: func_02FEB8 is the side test for a segment edge, func_02F878 the
 *   update of the aim point and func_02FB58 clamps a point to one segment.
 *   func_013878 is the turn step with a spring for the heading, and
 *   func_0147E8 sets the height of the position. The caller leaves its walking
 *   state when the result is 0.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x02EC28; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x02EC28 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad_00[0x20];
    Vec3 heading;
    char pad_2C[4];
    Vec3 position;
} Actor;

typedef struct {
    Vec3 position;
    float pad_0C;
} Waypoint;

typedef struct {
    char pad_00[4];
    Waypoint *points;
} Path;

typedef struct {
    float left[2];
    float right[2];
    float across[2];
} Edge;

typedef struct {
    Vec2 aim;
    Vec2 goal;
    float turn_x;
    float turn_z;
    Path *left;
    Path *right;
    float speed;
    float speed_rate;
    Edge *edges;
    unsigned char current;
    unsigned char wanted;
    char pad_2E[2];
    void *obstacles;
} Follower;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Spring speed_spring;
    float turn_spring[3];
    float speed;
    float reach;
} Settings;

extern float D_001DE61C;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_02FEB8(Vec3 *point, Edge *edge, Vec3 *position);
extern void func_02F878(Follower *follower, Vec3 *position);
extern int func_02FB58(Follower *follower, Vec3 *position, unsigned char segment);
extern int func_031800(void *obstacles, Vec3 *direction, Vec3 *position, Follower *follower);
extern void func_013878(Actor *actor, float *rate_x, float *rate_z, Vec3 *direction, float *spring);
extern int func_0147E8(Vec3 *position, float *height, int option, float reach);

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int FrameSteps(void)
{
    int steps = (int)(D_001DE61C * 59.998802f);
    int limit = 2;

    return *Min(&steps, &limit);
}

static __inline__ void StepSpring(float *x, float *v, float target, int steps, float stiffness, float damping, float limit)
{
    int i;

    for (i = 0; i < steps; i++) {
        *v = (target - *x) * stiffness - *v * damping;
        if (*v > limit) {
            *v = limit;
        } else if (*v < -limit) {
            *v = -limit;
        }
        *x += *v;
    }
}

static __inline__ void EaseSpeed(Follower *f, float target, Settings *s)
{
    StepSpring(&f->speed, &f->speed_rate, target, FrameSteps(), s->speed_spring.stiffness, s->speed_spring.damping, s->speed_spring.limit);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale3(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add3(Vec3 *d, const Vec3 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
}

static __inline__ float PlanarDistanceSq(const Vec2 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void PlanarOffset(Vec3 *d, const Vec2 *a, const Vec3 *b)
{
    d->y = 0.0f;
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ float PlanarLength(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ void GetPlanar(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void SetPlanar(Vec3 *d, const Vec2 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void CopyPlanar(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ int IsZero(float x, float epsilon)
{
    return fabsf(x) <= epsilon;
}

static __inline__ void Turn(Actor *actor, Follower *follower, Vec3 *direction, float *spring)
{
    func_013878(actor, &follower->turn_x, &follower->turn_z, direction, spring);
}

int func_02EC28(Follower *follower, Actor *actor, Settings *settings, unsigned int flags)
{
    Vec3 step;
    Vec3 direction;
    float distance;
    float length;

    if ((flags & 0x40) && settings->speed > 0.03333333507180214f) {
        float square = PlanarDistanceSq(&follower->goal, &actor->position);
        float near = follower->speed + settings->reach;
        float far = near + 1.0f;

        if (square > near * near && square < far * far) {
            EaseSpeed(follower, (settings->speed - 0.03333333507180214f) * (Sqrt(square) - near) + 0.03333333507180214f, settings);
        } else {
            EaseSpeed(follower, settings->speed, settings);
        }
    } else {
        EaseSpeed(follower, settings->speed, settings);
    }
    Copy3(&step, &actor->heading);
    Scale3(&step, follower->speed);
    PlanarOffset(&direction, &follower->aim, &actor->position);
    distance = PlanarLength(&direction);
    length = PlanarLength(&step);
    if (follower->wanted != follower->current) {
        if (follower->current < follower->wanted) {
            unsigned char next = follower->current + 1;

            if (func_02FEB8(&follower->left->points[next].position, &follower->edges[next], &actor->position)) {
                follower->current++;
                func_02F878(follower, &actor->position);
            }
        } else {
            unsigned char current = follower->current;

            if (!func_02FEB8(&follower->left->points[current].position, &follower->edges[current], &actor->position)) {
                follower->current--;
                func_02F878(follower, &actor->position);
            }
        }
    } else if (distance <= length + settings->reach) {
        Vec2 old;

        GetPlanar(&old, &actor->position);
        SetPlanar(&actor->position, &follower->goal);
        func_02FB58(follower, &actor->position, follower->current);
        if (!func_0147E8(&actor->position, 0, 0, 0.4000000059604645f)) {
            SetPlanar(&actor->position, &old);
        }
        return 0;
    }
    Add3(&actor->position, &step);
    if ((unsigned char)IsZero(distance, 9.999999747378752e-06f)) {
        CopyPlanar(&direction, &actor->heading);
    } else {
        float inverse = 1.0f / distance;

        direction.x *= inverse;
        direction.z *= inverse;
    }
    if (follower->obstacles != 0) {
        func_031800(follower->obstacles, &direction, &actor->position, follower);
    }
    func_02FB58(follower, &actor->position, follower->current);
    Turn(actor, follower, &direction, settings->turn_spring);
    func_0147E8(&actor->position, 0, 0, 0.4000000059604645f);
    return 1;
}
