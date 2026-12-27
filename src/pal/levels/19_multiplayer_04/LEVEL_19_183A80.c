/* RAC5 role
 * Symbol: func_183A80
 * Name: UpdateSurfaceMovementByFrameTime
 * Kind: descriptive
 * Subsystem: Surface movement
 * Confidence: medium
 * Behavior: Runs one frame of movement. Changes the states 3, 6 and 5 to 2,
 *   0 and 1, eases the speed toward its configured value with a limited
 *   spring, and builds the displacement from the heading, the speed and the
 *   frame scale, with a vertical part that falls over time in states 2 and 4.
 *   Then sweeps the object, steers it along an obstacle and applies the move.
 *   Returns 1 when the last call returns 0, otherwise 0 or 2.
 * Evidence: This is the multiplayer form of the single-player movement
 *   update and also multiplies by the frame scale. func_184FA8 selects the
 *   movement routine from the state word at +0x40. The exact meaning of the
 *   results 0 and 2 is not established.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x184E70
 */

/* LEVEL_19:0x184E70 -- per-frame update of a spring-driven object: remaps its mode word, steps the damped spring (at most two steps) towards the target, scales the direction vector, runs the movement helpers and returns 0, 1 or 2. */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Mat;

typedef struct {
    float f_00;
    float f_04;
} Vec;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
} Out;

typedef struct {
    char pad_00[0x24];
    Vec pos_24;
    char pad_2C[8];
    float x_34;
    float v_38;
    float w_3C;
    int state_40;
} Obj;

typedef struct {
    float k1_00;
    float k2_04;
    float lim_08;
    char pad_0C[0xC];
    float target_18;
} Cfg;

extern float D_0019BEA4;
extern float D_001E07B0;

extern void func_1049B8(Out *a0, Mat *a1, Vec *a2);
extern int func_183DC0(Obj *o, Out *v, char *b1, char *b2, void *p2, Cfg *cfg, int z);
extern int func_183F48(Obj *o, void *p2, void *p3, Cfg *cfg, int r, char *b1, char *b2);
extern int func_1847A8(Obj *o, void *p2, Out *v, Cfg *cfg);
extern int func_184FA8(Obj *o, void *p2, Out *v, Cfg *cfg, int p5);

static __inline__ int *MinA(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

int func_183A80(Obj *o, void *p2, void *p3, Cfg *cfg, int p5)
{
    int r;
    int n;
    int two;
    int steps;
    int i;
    int t;
    float k1;
    float k2;
    float lim;
    float target;
    float f;
    float k;
    float *xp;
    float *vp;
    Out v;
    char b1[16];
    char b2[16];

    r = 0;
    if (o->state_40 == 3) {
        o->state_40 = 2;
    } else if (o->state_40 == 6) {
        o->state_40 = 0;
    } else if (o->state_40 == 5) {
        o->state_40 = 1;
    }
    if (o->state_40 != 4) {
        target = cfg->target_18;
        xp = &o->x_34;
        k1 = cfg->k1_00;
        k2 = cfg->k2_04;
        lim = cfg->lim_08;
        n = (int)(D_0019BEA4 * 59.998802f);
        two = 2;
        steps = *MinA(&n, &two);
        vp = &o->v_38;
        for (i = 0; i < steps; i++) {
            f = (target - *xp) * k1 - *vp * k2;
            *vp = f;
            if (lim < f) {
                *vp = lim;
            } else if (f < -lim) {
                *vp = -lim;
            }
            *xp = *xp + *vp;
        }
    }
    func_1049B8(&v, (Mat *)o, &o->pos_24);
    k = o->x_34 * D_001E07B0;
    v.f_00 = v.f_00 * k;
    v.f_04 = v.f_04 * k;
    v.f_08 = v.f_08 * k;
    if (o->state_40 == 2 || o->state_40 == 4) {
        v.f_04 = v.f_04 + o->w_3C * D_001E07B0;
        o->w_3C = o->w_3C - D_001E07B0 * (0.011111112f * STEP * STEP);
    }
    t = func_183DC0(o, &v, b1, b2, p2, cfg, 0);
    if (o->state_40 != 4 && func_183F48(o, p2, p3, cfg, t, b1, b2) != 0) {
        if (o->state_40 == 0) {
            r = func_1847A8(o, p2, &v, cfg) == 0 ? 2 : 0;
        } else {
            r = 2;
        }
    }
    return func_184FA8(o, p2, &v, cfg, p5) != 0 ? r : 1;
}
