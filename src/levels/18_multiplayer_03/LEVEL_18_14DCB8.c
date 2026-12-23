/* RAC5 role
 * Symbol: func_14DCB8
 * Name: FlyTowardPoint
 * Kind: descriptive
 * Subsystem: Weapons / Bee mine
 * Confidence: high
 * Behavior: Moves a bee one step toward a point. It takes the direction to
 *   the point, turns the axes of the object toward it with a damped spring,
 *   adds the velocity times the speed of the bee to the position and applies
 *   the size of the bee to its axes. Returns the distance to the point before
 *   the step. The third argument is not read.
 * Evidence: func_0134B0 springs the forward axis and rebuilds the basis, and
 *   func_14E378 multiplies the three axes by a factor. LEVEL_01:0x170248, the
 *   state machine of the bee, passes 0.1 or 0.5 as the third argument.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14DCB8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x14DCB8 */
struct Info1715B0 {
    char pad0[0x10];
    char sub[0x40];
    float f50;
    char pad54[0xC];
    float f60;
};

struct Obj1715B0 {
    char pad0[0x20];
    float vel[3];
    char pad2C[4];
    float pos[3];
    char pad3C[0x1C];
    struct Info1715B0 *info;
};

extern char D_001D4FC0[];
extern char D_001CE2C8[];

extern float sqrtf(float x);
extern void func_0134B0(struct Obj1715B0 *o, char *p, float *dir, char *a, char *b);
extern void func_14E378(struct Obj1715B0 *o, float f);

static __inline__ void Sub1715B0(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Madd1715B0(float *dst, float *v, float t)
{
    dst[0] = dst[0] + v[0] * t;
    dst[1] = dst[1] + v[1] * t;
    dst[2] = dst[2] + v[2] * t;
}

float func_14DCB8(struct Obj1715B0 *o, float *t, float step)
{
    float d[3];
    float len;
    float dist2;
    float inv;
    float root;
    struct Info1715B0 *info;

    info = o->info;
    Sub1715B0(d, t, o->pos);
    dist2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (dist2 < 2.384185791015625e-07f) {
        len = 0.0f;
    } else {
        root = sqrtf(dist2);
        inv = 1.0f / root;
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        d[2] = d[2] * inv;
        len = root;
    }
    func_0134B0(o, info->sub, d, D_001D4FC0, D_001CE2C8);
    Madd1715B0(o->pos, o->vel, info->f50);
    func_14E378(o, info->f60);
    return len;
}
