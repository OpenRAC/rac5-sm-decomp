/* RAC5 role
 * Symbol: func_030B50
 * Name: MoveActorOnPath
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves an actor by a direction times a scale through func_014720
 *   and returns its result. When the path has a contact shape set and flag 2
 *   is clear, it passes the direction, the new position and the position one
 *   step further in the horizontal plane to func_0319C8. When flag 1 is clear,
 *   the volume of the path takes part in the move and the final position is
 *   clamped to it.
 * Evidence: The path record holds a volume at 0x10 and a shape set at 0x18.
 *   func_014720 adds the step and checks collisions, func_0319C8 runs the
 *   shape tests and func_084E90 clamps a point to a volume. The caller
 *   LEVEL_01_0307B0 passes a spring controlled speed as the scale. The names
 *   of the two flags are not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x030B50; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x030B50 */
typedef struct Vec2 {
    float x;
    float z;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Path {
    char pad00[0x10];
    struct Volume084890 *volume;
    char pad14[4];
    void *shapes;
} Path;

typedef struct Actor {
    char pad00[0x30];
    Vec3 pos;
} Actor;

extern int func_014720(Vec3 *pos, Vec3 *delta, void *checker, void *arg, float radius);
extern void func_0319C8(char *item, float *direction, float *position, float *hit);
extern int func_084E90(struct Volume084890 *vol, float *pos);

static inline int IsBounded(unsigned int flags)
{
    return !(flags & 1);
}

static inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline void OffsetFlat(Vec2 *out, const Vec3 *v, float x, float z)
{
    out->x = v->x + x;
    out->z = v->z + z;
}

int func_030B50(Path *path, Actor *actor, const Vec3 *direction, unsigned int flags, float scale)
{
    Vec3 delta;
    Vec2 hit;
    Vec4 ray;
    int result;

    Scale(&delta, direction, scale);
    result = func_014720(&actor->pos, &delta, IsBounded(flags) ? path->volume : 0, 0, 0.2f);
    if (path->shapes != 0 && !(flags & 2)) {
        OffsetFlat(&hit, &actor->pos, delta.x, delta.z);
        ray.x = direction->x;
        ray.y = direction->y;
        ray.z = direction->z;
        ray.w = 1.0f;
        func_0319C8((char *)path, &ray.x, &actor->pos.x, &hit.x);
    }
    if (IsBounded(flags)) {
        if (path->volume != 0)
            func_084E90(path->volume, &actor->pos.x);
    }
    return result;
}
