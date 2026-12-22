/* RAC5 role
 * Symbol: func_1A2218
 * Name: EaseToTarget
 * Kind: descriptive
 * Subsystem: Movement / Easing
 * Confidence: high
 * Behavior: Moves an object toward a target point. It returns 1 when the
 *   move is already marked done or when the horizontal distance is within the
 *   given squared radius, marking it done. Otherwise it computes the phase
 *   from the animation progress, sets each position component by a smooth step
 *   between the start point and the target, forces the height to 16.2, updates
 *   the facing and returns 0.
 * Evidence: The phase divides func_07C888 by func_07C808 for index 5, and
 *   func_013788 receives the two velocity fields and the target. The code
 *   clamps the phase at 0.0001 and 0.999.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A2218; one complete USA placement
 */

/* LEVEL_03.REL:0x1A2218 */
typedef struct {
    char pad0[0x40];
    float base[3];
    char pad4C[0xC];
    float vx;
    float vz;
    char pad60[0x50];
    unsigned char done;
} State;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    State *st;
} Obj;

extern float func_07C888(void *a0);
extern float func_07C808(void *a0, unsigned int index);
extern float func_013788(void *o, float *vx, float *vz, float *t, float *k);
extern float D_0023F8DC[];

static __inline__ void SubXZ(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[2] = a[2] - b[2];
}

static __inline__ float LenSqXZ(float *d)
{
    return d[0] * d[0] + d[2] * d[2];
}

static __inline__ float Ease(float t, float *a, float *b)
{
    float tt;
    if (t <= 0.0001f)
        return *a;
    if (0.999f <= t)
        return *b;
    tt = t * t;
    return (*b - *a) * (tt * -2.0f * t + tt * 3.0f) + *a;
}

static __inline__ void Ease3(float *d, float t, float *a, float *b)
{
    d[0] = Ease(t, &a[0], &b[0]);
    d[1] = Ease(t, &a[1], &b[1]);
    d[2] = Ease(t, &a[2], &b[2]);
}

int func_1A2218(Obj *o, float *tg, float rr)
{
    State *s = o->st;
    float d[3];
    float t;

    if (s->done)
        return 1;
    SubXZ(d, tg, o->pos);
    if (LenSqXZ(d) <= rr) {
        s->done = 1;
        return 1;
    }
    t = func_07C888(o) / func_07C808(o, 5);
    if (t <= 1.0f) {
        Ease3(o->pos, t, s->base, tg);
        o->pos[1] = 16.2f;
        func_013788(o, &s->vx, &s->vz, tg, D_0023F8DC);
    }
    return 0;
}
