/* RAC5 role
 * Symbol: func_17FA70
 * Name: GetVisibleTarget
 * Kind: inferred
 * Subsystem: Actors / Target tracking
 * Confidence: medium
 * Behavior: Returns the target linked to an object when two tests succeed:
 *   the direction from D_0021C8C0 to the target lies within about 40 degrees
 *   of its forward vector in the ground plane, and the object is within the
 *   square root of two units of the target in the ground plane. Returns zero
 *   otherwise.
 * Evidence: D_0021C8C0 is read as a transform with a forward vector at 0x20
 *   and a position at 0x30; the direction is normalized before the dot product
 *   is compared with 0.7679449. The caller compares the result with the linked
 *   target to choose a state. Whose transform D_0021C8C0 holds is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17FA70; one complete USA placement
 */

/* LEVEL_09.REL:0x17FA70 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
} View;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Target;

typedef struct {
    Target *target;
} Links;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x18];
    Links *links;
} Object;

extern View D_0021C8C0;
extern float sqrtf(float value);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void Scale(Vec2 *v, float scale)
{
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void Normalize(Vec2 *v)
{
    float square = v->x * v->x + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f;

        square = scale / Sqrt(square);
        Scale(v, square);
    }
}

static __inline__ float DistanceSquaredXZ(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

Target *func_17FA70(Object *object)
{
    Links *links = object->links;
    Target *target = links->target;
    Target *visible;
    Vec2 direction;

    direction.x = target->position.x - D_0021C8C0.position.x;
    direction.z = target->position.z - D_0021C8C0.position.z;
    Normalize(&direction);
    if (D_0021C8C0.forward.x * direction.x + D_0021C8C0.forward.z * direction.z >= 0.7679449319839478f) {
        visible = links->target;
        if (!(DistanceSquaredXZ(&object->position, &visible->position) < 2.0f))
            visible = 0;
    } else {
        visible = 0;
    }
    return visible;
}
