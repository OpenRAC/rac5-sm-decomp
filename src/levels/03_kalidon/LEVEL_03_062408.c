/* RAC5 role
 * Symbol: func_062408
 * Name: UpdateSwingState
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: low
 * Behavior: Per-frame update of one movement state of the hero. After the
 *   axis step and the refresh of the camera data it moves a value toward its
 *   target with a damped spring whose speed is limited, up to two times per
 *   frame. It then measures the distance to the followed object, steps the
 *   fade value, sets the input flag 0x10 except in states 11 and 12, handles a
 *   pending reset and sets bit 6 of the object flags.
 * Evidence: func_047788 moves the object along its axis, func_0533A8
 *   refreshes the position, func_063380 stores a planar distance, func_063778
 *   steps the shared fade value and func_061F38 resets a helper state. What
 *   the spring value controls is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x062408; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x062408 */
typedef struct {
    char pad0[0x108];
    unsigned short state;
    char pad1[0x23C - 0x10A];
    float x;
    float target;
    float v;
    float k;
    float damp;
    float lim;
    char pad2[0x968 - 0x254];
    long long flags;
} Obj;
typedef struct {
    char pad0[0x44];
    unsigned char bits;
} Glob;

extern float D_0020791C;
extern Glob D_00253FD8;
extern void func_047788(Obj *o, float f0, float f1, float f2, int a, int b);
extern void func_0533A8(Obj *o);
extern void func_063380(Obj *o, void *a, void *b);
extern void func_063778(Obj *o);
extern void func_061F38(Obj *o);
extern void func_0B6FC0(int a);

static inline int MinInt(int a, int b)
{
    int *p = (a >= b) ? &b : &a;
    return *p;
}

void func_062408(Obj *o)
{
    int cnt;
    float *x;
    float *v;
    float t;
    float target;
    float k;
    float damp;
    float lim;
    func_047788(o, 0.4f, 0.3f, 0.1f, 0x68, 0);
    func_0533A8(o);
    cnt = MinInt((int)(D_0020791C * 59.998802185058594f), 2);
    target = o->target;
    damp = o->damp;
    lim = o->lim;
    k = o->k * 1.5f;
    x = &o->x;
    v = &o->v;
    if (cnt > 0) do {
        t = (target - *x) * k - *v * damp;
        *v = t;
        if (t > lim)
            *v = lim;
        else if (t < -lim)
            *v = -lim;
        *x = *x + *v;
    } while (--cnt != 0);
    func_063380(o, &D_00253FD8, (char *)&D_00253FD8 + 0x24);
    func_063778(o);
    if ((unsigned)(o->state - 0xB) >= 2)
        D_00253FD8.bits |= 0x10;
    if (D_00253FD8.bits & 2) {
        func_061F38(o);
        D_00253FD8.bits &= 0xFD;
    }
    o->flags |= 0x40;
    func_0B6FC0(1);
}
