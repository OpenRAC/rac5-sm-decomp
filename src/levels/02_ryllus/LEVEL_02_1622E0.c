/* RAC5 role
 * Symbol: func_1622E0
 * Name: AdvancePathPoint
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Increments the path index in the state record and returns 0 when
 *   it reaches the number of points. Otherwise it stores the x and z of the
 *   new point as the target, normalizes the planar direction from the object
 *   to it, stores the perpendicular of that direction in the state, and
 *   returns 1.
 * Evidence: The index is compared with the count of the path record and
 *   selects a 16-byte point. The stored vector is (dz, 0, -dx) of the
 *   normalized direction. What reads the perpendicular afterwards is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1622E0; one complete USA placement
 */

/* LEVEL_02.REL:0x1622E0 */
typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0x14 - 8];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    char pad04[0x14];
    Vec2 target;
    Vec3 side;
    char pad2C[0x3C - 0x2C];
    unsigned char index;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x54 - 0x3C];
    State *state;
} Obj;

extern float sqrtf(float x);

static __inline__ void SetTarget(Vec2 *d, const Point *p)
{
    d->x = p->x;
    d->z = p->z;
}

static __inline__ void Direction(Vec3 *d, const Vec2 *to, const Vec3 *from)
{
    d->y = 0.0f;
    d->x = to->x - from->x;
    d->z = to->z - from->z;
}

static __inline__ void ScaleXZ(Vec3 *v, float k)
{
    v->x = k * v->x;
    v->z = k * v->z;
}

static __inline__ float SetLengthXZ(Vec3 *v, float length)
{
    float k = v->x * v->x + v->z * v->z;
    float old = 0.0f;

    if (!(k < 2.384185791015625e-07f)) {
        old = sqrtf(k);
        k = length / old;
        ScaleXZ(v, k);
    }
    return old;
}

int func_1622E0(Obj *o)
{
    State *s = o->state;
    Path *path = s->path;
    Vec3 dir;

    if (!(++s->index < path->count))
        return 0;
    SetTarget(&s->target, &path->points[s->index]);
    Direction(&dir, &s->target, &o->pos);
    SetLengthXZ(&dir, 1.0f);
    s->side.x = dir.z;
    s->side.y = 0.0f;
    s->side.z = -dir.x;
    return 1;
}
