/* RAC5 role
 * Symbol: func_19C1F8
 * Name: ResolvePickupBounce
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Reports a landing for a slow horizontal descent onto a sufficiently upward-
 *   facing surface. Otherwise ignores separating motion or redirects the pickup with
 *   random sideways spread and half its incoming normal speed.
 * Evidence: func_19C590 checks the result. A normal Y of at least 0.7 and horizontal
 *   speed below 1.25 allow landing. The half-impact test always passes after the
 *   separating check.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x19D6A0
 */
struct Motion;

struct Obj19C590 {
    char pad00[0x30];
    float pos30[3];
    char pad3c[0x18];
    struct Motion *motion;
};

#define SURFACE_OBJECT Obj19C590
/* Shared contact response for the two observed level object layouts. */

struct Vector3 {
    float x, y, z;
};

struct Motion {
    struct Vector3 velocity;
    float spin;
};

extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

static __inline__ float Dot(const struct Vector3 *a, const struct Vector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(struct Vector3 *v, const struct Vector3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ void Scale(struct Vector3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;
    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int surface_response(struct SURFACE_OBJECT *o, float *hit, float *position, void *surface)
{
    const struct Vector3 *normal = surface;
    struct Motion *motion = o->motion;
    struct Vector3 *velocity = &motion->velocity;
    struct Vector3 tangent;
    float impact, speed, tangentLengthSquared, perturbation, spread;

    (void)hit;
    (void)position;
    impact = -Dot(normal, velocity);
    if (impact < 0.0f)
        return 0;
    if (0.7f <= normal->y && velocity->y < 0.0f &&
        (-0.048f <= velocity->y || -0.048f <= impact * 0.5f) &&
        velocity->x * velocity->x + velocity->z * velocity->z < 1.5625f)
        return 1;

    AddScaled(velocity, normal, impact);
    Scale(velocity, 0.95f);
    tangent.x = normal->y * velocity->z - normal->z * velocity->y;
    tangent.y = normal->z * velocity->x - normal->x * velocity->z;
    tangent.z = normal->x * velocity->y - normal->y * velocity->x;
    speed = sqrtf(Dot(velocity, velocity));
    tangentLengthSquared = Dot(&tangent, &tangent);
    if (9.99999943962492920912371441308427e-11f < tangentLengthSquared) {
        Scale(&tangent, 1.0f / sqrtf(tangentLengthSquared));
        perturbation = RandRange(-0.8f, 0.8f);
        spread = speed * perturbation;
        Scale(velocity, 1.0f - fabsf(perturbation));
        AddScaled(velocity, &tangent, spread);
    } else {
        motion->spin = 0.0f;
    }
    AddScaled(velocity, normal, impact * 0.5f);
    return 0;
}

int func_19C1F8(struct Obj19C590 *o, float *hit, float *position, void *surface)
{
    return surface_response(o, hit, position, surface);
}
