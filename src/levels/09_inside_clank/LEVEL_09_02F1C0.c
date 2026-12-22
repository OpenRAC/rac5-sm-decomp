/* RAC5 role
 * Symbol: func_02F1C0
 * Name: StepTowardGoalPoint
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves an object by one step vector toward the goal point given
 *   by func_02E7C8, or places it on the goal when the remaining horizontal
 *   distance is within the step. Optional volume and avoidance checks run
 *   unless flag bits 0 or 1 disable them, and the object is turned toward its
 *   direction of travel. It then compares the ground distance with the fall
 *   speed: it returns 5 after settling on the ground, or 4 after applying the
 *   vertical speed and gravity.
 * Evidence: func_10A9F0 returns a surface index and writes the distance that
 *   is subtracted from the height, func_013878 receives the normalized
 *   direction and the turn parameters, and func_081270 receives the volume and
 *   the new position. The meaning of the last float parameter, which is passed
 *   by a caller and not read here, is unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x02F1C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x02F1C0 */
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Vec2 { float x, z; } Vec2;

typedef struct Goal {
    Vec2 target;
    float f08;
    float f0C;
    void *volume;
    char pad_14[4];
    void *w18;
    char pad_1C[8];
    float vy;
    unsigned char b28;
    unsigned char b29;
} Goal;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
} Obj;

typedef struct Phys {
    char pad_00[0xC];
    float c[4];
    float g;
} Phys;

extern int func_02E7C8(Goal *g, Vec2 *out, Vec3 *pos);
extern int func_081270(void *volume, Vec3 *pos);
extern void func_02FB30(Goal *g, Vec3 *d, Vec3 *pos, Vec2 *q);
extern void func_013878(Obj *o, float *a, float *b, Vec3 *d, float *c);
extern int func_10A9F0(Vec3 *pos, float *out);
extern float sqrtf(float x);

static __inline__ void Add3(Vec3 *o, const Vec3 *a)
{
    o->x += a->x;
    o->y += a->y;
    o->z += a->z;
}

static __inline__ void SetXZ(Vec3 *o, const Vec2 *a)
{
    o->x = a->x;
    o->z = a->z;
}

static __inline__ float LengthXZ(const Vec3 *a)
{
    return sqrtf(a->x * a->x + a->z * a->z);
}

static __inline__ void Delta(Vec3 *d, const Vec2 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
    d->y = 0.0f;
}

static __inline__ int KeepsVolume(unsigned int flags)
{
    return (flags & 1) == 0;
}

static __inline__ int Near(float v)
{
    return __builtin_fabsf(v) <= 9.9999997e-06f;
}

int func_02F1C0(Goal *g, Obj *o, Vec3 *v, Phys *ph, unsigned int flags, float amount)
{
    Vec2 q;
    Vec3 d;
    float r;
    float len;
    float step;
    float inv;
    int hit;
    int k;

    hit = func_02E7C8(g, &q, &o->pos);
    Delta(&d, &q, &o->pos);
    len = LengthXZ(&d);
    step = LengthXZ(v);
    if (hit && len <= step) {
        SetXZ(&o->pos, &g->target);
    } else {
        Add3(&o->pos, v);
        if (g->volume != 0 && KeepsVolume(flags))
            func_081270(g->volume, &o->pos);
        if (g->w18 != 0 && (flags & 2) == 0)
            func_02FB30(g, &d, &o->pos, &q);
        if (!(unsigned char)Near(len)) {
            inv = 1.0f / len;
            d.x *= inv;
            d.y *= inv;
            d.z *= inv;
            func_013878(o, &g->f08, &g->f0C, &d, ph->c);
        }
    }
    k = func_10A9F0(&o->pos, &r);
    if (k != -1 && r <= -g->vy) {
        o->pos.y -= r;
        g->b29 = 0;
        return 5;
    }
    o->pos.y += g->vy;
    g->vy -= ph->g;
    return 4;
}
