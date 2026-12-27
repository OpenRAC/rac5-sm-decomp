/* RAC5 role
 * Symbol: func_05C740
 * Name: FollowPathPoint
 * Kind: descriptive
 * Subsystem: Player / View on a path
 * Confidence: medium
 * Behavior: Computes a point on a path a fixed distance ahead of the object
 *   and stores it as the target of a three-axis spring. It returns 0 when the
 *   path gives no point. On the first call the spring starts at a point ahead
 *   of the object along the view direction; on later calls it is shifted by
 *   the given offset and moves toward the target with damping. The output is
 *   the spring position turned by an angle around the object, and the result
 *   is 1.
 * Evidence: func_05C028 evaluates the path at a distance and returns 0 past
 *   its end, func_12A358 builds a rotation matrix from an angle and
 *   func_12BF68 applies it. The accepted caller at 0x057A78 passes the output
 *   on as a view point. The meaning of the angle is not known.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x05C8C8
 */

/* LEVEL_02.REL:0x05C8C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Spring {
    Vec3 pos;
    Vec3 vel;
    Vec3 target;
} Spring;

typedef struct Obj {
    char pad000[0x30];
    Vec3 pos;
    char pad03C[0xC88 - 0x3C];
    int segment;
    float w0C8C;
    float w0C90;
    float distance;
    char pad0C98[0xD4C - 0xC98];
    float lead;
    char pad0D50[0xD58 - 0xD50];
    float angle;
    char pad0D5C[4];
    Spring spring;
    unsigned char following;
} Obj;

typedef struct View {
    char pad00[0x20];
    Vec3 forward;
} View;

typedef struct Curve Curve;

extern void func_040D18(void *obj);
extern int func_05C028(Vec3 *out, float distance, float a, int segment, Curve *path, float d);
extern View *func_003450(void);
extern void func_12A358(float *m, float angle);
extern void func_12BF68(Vec3 *out, float *m, Vec3 *in);

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void StepSpring(Spring *s)
{
    float *p = &s->pos.x;
    int i;

    for (i = 0; i < 3; i++) {
        float target = p[i + 6];
        float offset = p[i] - target;
        float vel = (p[i + 3] + offset * (0.083333336f * STEP)) * 0.8464817f;
        float next = vel + offset * 0.8464817f;

        p[i] = next + target;
        p[i + 3] = vel - next * (0.083333336f * STEP);
    }
}

static inline void ResetSpring(Spring *s, Vec3 *pos)
{
    s->target.x = pos->x;
    s->target.y = pos->y;
    s->target.z = pos->z;
    s->pos.x = pos->x;
    s->pos.y = pos->y;
    s->pos.z = pos->z;
    s->vel.x = s->vel.y = s->vel.z = 0.0f;
}

static inline int PointOnPath(Obj *o, Curve *path, float lead)
{
    return func_05C028(&o->spring.target, o->distance + lead, o->w0C90, o->segment, path, o->w0C8C);
}

int func_05C740(Vec3 *out, Obj *o, Curve *path, Vec3 *delta)
{
    Vec3 v;
    float m[12];
    int was;

    func_040D18(o);
    was = o->following;
    o->following = PointOnPath(o, path, o->lead);
    if (!o->following)
        return 0;
    if (was) {
        Add(&o->spring.pos, &o->spring.pos, delta);
        StepSpring(&o->spring);
    } else {
        AddScaled(&v, &o->pos, &func_003450()->forward, o->lead);
        ResetSpring(&o->spring, &v);
    }
    Sub(&v, &o->spring.pos, &o->pos);
    func_12A358(m, o->angle);
    func_12BF68(&v, m, &v);
    Add(out, &o->pos, &v);
    return 1;
}
