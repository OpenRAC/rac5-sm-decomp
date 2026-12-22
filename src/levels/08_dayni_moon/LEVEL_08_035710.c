/* RAC5 role
 * Symbol: func_035710
 * Name: SteerTowardPoint
 * Kind: descriptive
 * Subsystem: Actors / Steering
 * Confidence: high
 * Behavior: Takes the horizontal direction from the object's position to the
 *   target point, normalizes it and measures its angle to the object's forward
 *   row with acosf on a clamped dot product. The angle is made negative when
 *   the cross product with the forward row is positive. The angle divided by
 *   the rate field, clamped to -1..1, is passed to func_035FD0 with the
 *   steering state.
 * Evidence: acosf and sqrtf are imports, and func_035FD0 filters the value
 *   over the frame time before it uses it. The kind of object that is steered
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x035710; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x035710 */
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
    Vec3 pos;
} Obj;

typedef struct {
    char pad00[8];
    float rate;
} Params;

extern float sqrtf(float x);
extern float acosf(float x);
extern void func_035FD0(float *state, Obj *o, Params *p, float turn);

static __inline__ const float *Pick(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ float Clamp(float v, float lo, float hi)
{
    return *Pick(&v, &lo, &hi);
}

static __inline__ void Scale(Vec2 *v, float k)
{
    v->x = k * v->x;
    v->z = k * v->z;
}

static __inline__ float SetLength(Vec2 *v, float length)
{
    float sq = v->x * v->x + v->z * v->z;
    float len;

    if (sq < 2.384185791015625e-07f)
        return 0.0f;
    len = sqrtf(sq);
    sq = length / len;
    Scale(v, sq);
    return len;
}

static __inline__ float Dot(const Vec2 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Cross(const Vec2 *a, const Vec3 *b)
{
    return b->z * a->x - b->x * a->z;
}

void func_035710(float *state, Obj *o, Vec3 *target, Params *p)
{
    Vec2 d;
    float angle;

    d.x = target->x - o->pos.x;
    d.z = target->z - o->pos.z;
    SetLength(&d, 1.0f);
    angle = acosf(Clamp(Dot(&d, &o->forward), -1.0f, 1.0f));
    if (Cross(&d, &o->forward) > 0.0f)
        angle = -angle;
    func_035FD0(state, o, p, Clamp(angle / p->rate, -1.0f, 1.0f));
}
