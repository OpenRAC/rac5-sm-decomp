/* RAC5 role
 * Symbol: func_154EA8
 * Name: TurnTowardTargetInWindow
 * Kind: descriptive
 * Subsystem: Moby / Aim state
 * Confidence: high
 * Behavior: When the current action has ended it asks the decision step for
 *   the next state and changes to it. Otherwise, while the action time is
 *   between one sixth and eight fifteenths of a second, it takes the
 *   horizontal unit direction to the aimed object, measures the signed angle
 *   from the current facing, divides it by the number of frames left in the
 *   window, and rotates the object by that share.
 * Evidence: func_06FBB8 reports the end of the action and func_1548F0 is the
 *   accepted decision step whose result goes to func_154A90. acosf gives the
 *   angle, func_103828 builds a rotation from it and func_104808 applies the
 *   matrix to the object. The class that owns the state is not named by the
 *   callback table.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x154EA8; one complete USA placement
 */

/* LEVEL_19.REL:0x154EA8 */
typedef struct {
    char pad0[0x30];
    float x;
    char pad1[4];
    float z;
} Tgt;

typedef struct {
    char pad0[0x40];
    Tgt *tgt;
} Aim;

typedef struct {
    char pad0[8];
    float rate;
} Step;

typedef struct {
    char pad0[0x20];
    float dir[3];
    char padx[4];
    float x;
    char pad1[4];
    float z;
    char pad2[0x45 - 0x3C];
    unsigned char b45;
    char pad3[0x48 - 0x46];
    Step *step;
    char pad4[0x58 - 0x4C];
    Aim *aim;
} Obj;

extern float sqrtf(float);
extern float acosf(float);
extern float ceilf(float);
extern int func_06FBB8(Obj *, int);
extern int func_1548F0(Obj *);
extern void func_154A90(Obj *, int, int);
extern float func_06FB90(Obj *);
extern void func_103828(float *, float);
extern void func_104808(Obj *, Obj *, float *);

static __inline__ float *Clamp(float *x, float *lo, float *hi)
{
    return (*x < *lo) ? lo : (*hi < *x) ? hi : x;
}

static __inline__ void SetLength2(float *v, float length)
{
    float l = v[0] * v[0] + v[1] * v[1];
    float n;

    if (!(l < 2.384185791015625e-07f)) {
        n = sqrtf(l);
        l = length / n;
        v[0] = l * v[0];
        v[1] = l * v[1];
    }
}

void func_154EA8(Obj *o)
{
    float d[2];
    float m[12];
    float t;
    float n;
    float ang;
    Tgt *tg;
    float *p;

    if (func_06FBB8(o, 0)) {
        int r = func_1548F0(o);

        func_154A90(o, o->b45, r);
        return;
    }
    t = func_06FB90(o);
    if (0.1666666716337204f <= t && t + 9.999999747378752e-06f < 0.5333333611488342f) {
        float c, lo, hi;

        tg = o->aim->tgt;
        d[0] = tg->x - o->x;
        d[1] = tg->z - o->z;
        SetLength2(d, 1.0f);
        p = o->dir;
        c = d[0] * p[0] + d[1] * p[2];
        lo = -1.0f;
        hi = 1.0f;
        ang = acosf(*Clamp(&c, &lo, &hi));
        if (p[2] * d[0] - p[0] * d[1] < 0.0f)
            ang = -ang;
        n = ceilf((float)(int)((0.5333333611488342f - t) / o->step->rate * 30.0f));
        if (!(n < 1.0f)) {
            func_103828(m, ang / n);
            func_104808(o, o, m);
        }
    }
}
