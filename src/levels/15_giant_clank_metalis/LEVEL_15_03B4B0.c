/* RAC5 role
 * Symbol: func_03B4B0
 * Name: StepAlongAxis
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves an actor by a step along its axis vector. A sphere at the
 *   new position, with an enlarged radius when the actor is grounded and
 *   func_02E170 returns 0, is pushed out of the world and may be changed by
 *   the callback of the actor. The part of the result along the axis is
 *   removed and then put back: the old part in state 0x1B or when the new part
 *   minus the step is not above it, otherwise the new part minus the step. In
 *   that last case for an actor that is not grounded it also clears one field
 *   and stores the height twice.
 * Evidence: func_01AED0 pushes a sphere out of the world, the axis is the
 *   vector at 0x2F4 and the callback at 0xFE8 receives the sphere position.
 *   Callers pass the mask 0x68, 0 and constants such as 0.75, 0.4 and 0.2. The
 *   names of the states and height fields are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03B4B0, LEVEL_21.REL + 0x03B4B0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03B4B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    char pad_000[0x30];
    Vec3 position;
    char pad_03C[0xC4];
    short state;
    char pad_102[0x66];
    int grounded;
    char pad_16C[0x170];
    float height_2DC;
    float height_2E0;
    int at_2E4;
    char pad_2E8[0xC];
    Vec3 axis;
    char pad_300[0xCE8];
    void (*adjust)(Vec3 *position);
} Actor;

extern int func_02E170(Actor *actor);
extern void func_01AED0(Vec3 *position, int mask, int value, float radius);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale3(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Settle(Actor *actor, Vec3 *center, float step)
{
    Vec3 before;
    Vec3 along;
    float old;
    float now;

    old = Dot3(&actor->position, &actor->axis);
    Scale3(&before, &actor->axis, old);
    now = Dot3(center, &actor->axis);
    Scale3(&along, &actor->axis, now);
    Sub3(&actor->position, center, &along);
    if (actor->state == 0x1B) {
        Add3(&actor->position, &actor->position, &before);
    } else if (actor->grounded != 0) {
        Scale3(&along, &actor->axis, now - step);
        Add3(&actor->position, &actor->position, &along);
    } else if (old < now - step) {
        Scale3(&along, &actor->axis, now - step);
        Add3(&actor->position, &actor->position, &along);
        actor->at_2E4 = 0;
        actor->height_2DC = actor->position.y;
        actor->height_2E0 = actor->position.y;
    } else {
        Add3(&actor->position, &actor->position, &before);
    }
}

void func_03B4B0(Actor *actor, float step, float radius, float lift, int mask, int value)
{
    Sphere sphere;
    Vec3 move;

    Copy3(&sphere.center, &actor->position);
    Scale3(&move, &actor->axis, step);
    Add3(&sphere.center, &sphere.center, &move);
    sphere.radius = radius;
    if (func_02E170(actor) == 0 && actor->grounded != 0)
        sphere.radius += lift;
    func_01AED0(&sphere.center, mask, value, sphere.radius);
    if (actor->adjust != 0)
        actor->adjust(&sphere.center);
    Settle(actor, &sphere.center, step);
}
