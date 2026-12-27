/* RAC5 role
 * Symbol: func_1E31F8
 * Name: UpdateSurfaceMovement
 * Kind: descriptive
 * Subsystem: Surface movement
 * Confidence: medium
 * Behavior: Runs one frame of movement. Changes the states 3, 6 and 5 to 2,
 *   0 and 1, eases the speed toward its configured value with a limited
 *   spring, and builds the displacement from the heading and the speed, with a
 *   vertical part that falls over time in states 2 and 4. Then sweeps the
 *   object, steers it along an obstacle and applies the move. Returns 1 when
 *   the last call returns 0, otherwise 0 or 2.
 * Evidence: func_1E3518 sweeps a sphere against the level, func_1E3780
 *   steers the heading and func_1E47E0 moves the object by state; func_12BF00
 *   turns the stored heading into a vector. The frame time D_00203F1C is
 *   scaled by 59.9988, so the spring runs at most two steps at a frame rate of
 *   60. The exact meaning of the results 0 and 2 is not established.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1E4700
 */

/* LEVEL_02:0x1E4700 -- steps a spring-damped bobbing object and resolves its movement. */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { float f0, f1, f2; float pad[3]; float f18; } Cfg;
typedef struct {
    char pad0[0x24];
    char f24[0x10];
    float pos;
    float vel;
    float vy;
    int state;
} Obj;

extern float D_00203F1C;
extern void func_12BF00(float *, Obj *, void *);
extern int func_1E3518(Obj *, float *, float *, float *, int, Cfg *, int);
extern int func_1E3780(Obj *, int, int, Cfg *, int, float *, float *);
extern int func_1E3FE0(Obj *, int, float *, Cfg *);
extern int func_1E47E0(Obj *, int, float *, Cfg *, int);

static inline void spring(float *pos, float *vel, float target, float k, float damp, float limit, int steps)
{
    int i;

    i = steps;
    if (i > 0) do {
        float v = (target - *pos) * k - *vel * damp;

        *vel = v;
        if (limit < v)
            *vel = limit;
        else if (v < -limit)
            *vel = -limit;
        *pos = *pos + *vel;
    } while (--i);
}

int func_1E31F8(Obj *o, int p1, int p2, Cfg *cfg, int p4)
{
    float dir[4];
    float va[4];
    float vb[4];
    int lim;
    int n;
    int *cnt;
    int res;
    int hit;
    int r;

    res = 0;
    if (o->state == 3)
        o->state = 2;
    else if (o->state == 6)
        o->state = 0;
    else if (o->state == 5)
        o->state = 1;
    if (o->state != 4) {
        lim = 2;
        n = (int)(D_00203F1C * 59.998802185058594f);
        cnt = lim <= n ? &lim : &n;
        spring(&o->pos, &o->vel, cfg->f18, cfg->f0, cfg->f1, cfg->f2, *cnt);
    }
    func_12BF00(dir, o, o->f24);
    dir[0] = dir[0] * o->pos;
    dir[1] = dir[1] * o->pos;
    dir[2] = dir[2] * o->pos;
    if (o->state == 2 || o->state == 4) {
        dir[1] = dir[1] + o->vy;
        o->vy = o->vy - (0.01111111231148243f * STEP * STEP);
    }
    hit = func_1E3518(o, dir, va, vb, p1, cfg, 0);
    if (o->state != 4) {
        if (func_1E3780(o, p1, p2, cfg, hit, va, vb)) {
            if (o->state == 0) {
                r = func_1E3FE0(o, p1, dir, cfg);
                res = r == 0 ? 2 : 0;
            } else {
                res = 2;
            }
        }
    }
    r = func_1E47E0(o, p1, dir, cfg, p4);
    return r ? res : 1;
}
