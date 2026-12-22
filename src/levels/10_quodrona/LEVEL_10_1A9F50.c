/* RAC5 role
 * Symbol: func_1A9F50
 * Name: SteerTowardTarget
 * Kind: descriptive
 * Subsystem: Gameplay / Actor movement
 * Confidence: medium
 * Behavior: Leaves the current state through func_1A8E40 when func_1E2ED0 or
 *   func_1AA360 reports a result. Otherwise it takes the flat direction from
 *   the actor to its target, normalises it unless it is almost zero and passes
 *   it to func_013620 to turn the actor's heading. It then pushes along the
 *   heading, or against it when the flip byte is clear, through func_030A68.
 *   When the timer byte is zero it requests state 0x16, otherwise it lowers
 *   the timer by one.
 * Evidence: The direction is the target position minus the actor position
 *   with a zero vertical part; the accepted func_013620 steps a heading toward
 *   a target and func_030A68 takes a body and a spring. The names of states
 *   0x16 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A9F50; one complete USA placement
 */

/* LEVEL_10.REL:0x1A9F50 */
typedef struct { float x, y, z; } V3;
typedef struct {
    char pad0[0x30];
    V3 pos;
} Tgt;
typedef struct {
    char pad0[0x40];
    Tgt *tgt;
} Ctl;
typedef struct {
    char pad0[0x7C];
    unsigned char timer;
    unsigned char flip;
} St;
typedef struct {
    V3 v;
    char pad0C[0x30 - 0x0C];
    V3 pos;
    char pad3C[0x54 - 0x3C];
    Ctl *ctl;
    St *st;
} Obj;
extern char D_0022F484[];
extern char D_0022F478[];
extern float sqrtf(float x);
extern int func_1E2ED0(Obj *o);
extern int func_1A93C0(Obj *o);
extern void func_1A8E40(Obj *o, int v);
extern int func_1AA360(Obj *o);
extern void func_013620(Obj *o, void *a, void *b, V3 *d, void *e);
extern void func_030A68(Ctl *c, Obj *o, void *a, V3 *e, int f);

void func_1A9F50(Obj *o)
{
    Ctl *c;
    Tgt *t;
    St *s;
    V3 d;
    V3 e;
    float len;

    c = o->ctl;
    s = o->st;
    if (func_1E2ED0(o) != 0) {
        func_1A8E40(o, func_1A93C0(o));
        return;
    }
    if (func_1AA360(o) != 0) {
        func_1A8E40(o, 0x17);
        return;
    }
    d.y = 0.0f;
    t = c->tgt;
    d.x = t->pos.x - o->pos.x;
    d.z = t->pos.z - o->pos.z;
    len = d.x * d.x + d.z * d.z;
    if (!(len < 2.3841858e-07f)) {
        float one = 1.0f;

        len = one / sqrtf(len);
        d.x = len * d.x;
        d.z = len * d.z;
    }
    func_013620(o, (char *)c + 8, (char *)c + 12, &d, D_0022F484);
    if (s->flip != 0) {
        e.x = o->v.x;
        e.y = o->v.y;
        e.z = o->v.z;
    } else {
        e.x = -o->v.x;
        e.y = -o->v.y;
        e.z = -o->v.z;
    }
    func_030A68(c, o, D_0022F478, &e, 0);
    if (s->timer == 0)
        func_1A8E40(o, 0x16);
    else
        s->timer--;
}
