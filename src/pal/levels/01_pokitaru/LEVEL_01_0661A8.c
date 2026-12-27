/* RAC5 role
 * Symbol: func_0661A8
 * Name: UpdateGrappleTarget
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Find a target in front if none is stored and stop if the search fails. Update
 *   the previous attachment, set the grapple flags and start a rise of 0.096 per frame.
 * Evidence: State 37 of func_042078 runs this step. FindTargetInFront supplies the target
 *   for UpdateGrapple. func_03EB20 adds the rate to a clamped effect value.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x066320
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_0000[0x5AC];
    void *f_5AC;
    char pad_05B0[0x41F];
    unsigned char f_9CF;
    char pad_09D0[0x1BC];
    void *f_B8C;
    char pad_0B90[0x3B];
    unsigned char f_BCB;
    char pad_0BCC[0x3F8];
    float f_FC4;
} Obj;

extern void *func_065C38(void *p, int a);
extern void func_17BCC8(void *p);
extern void func_0679E0(Obj *o);
extern void func_066348(Obj *o);
extern void func_066230(Obj *o);

void func_0661A8(Obj *a0)
{
    void *p;
    void *q;

    if (a0->f_B8C == 0) {
        p = func_065C38(a0, 0);
        a0->f_B8C = p;
        if (p == 0)
            return;
    }
    q = a0->f_5AC;
    if (q != 0)
        func_17BCC8(q);
    a0->f_BCB = 0;
    a0->f_9CF = 1;
    a0->f_FC4 = (0.06666667f * STEP * STEP);
    func_0679E0(a0);
    func_066348(a0);
    func_066230(a0);
}
