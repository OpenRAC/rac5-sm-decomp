/* RAC5 role
 * Symbol: func_04DE08
 * Name: CheckRailAttackRange
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Advance the attack timer and test two regions for hits on integer ticks 5
 *   through 11.
 * Evidence: UpdateGrindRail calls this in rail state 6. func_0FE030 transforms two
 *   different offsets for HitObjectsInRange. The bounds divide 5.33333 and 13.33333 by
 *   30/25.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x04DF30
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct O {
    char pad[0x20];
    char sub[0x57C];
    int v59c;
    char pad5a0[0x740];
    float t;
};
extern void func_0FE030(void *buf, struct O *o, void *src);
extern void func_04DCD0(void *buf, int a, int b, float x, float y, void *p, int c, int d);
extern char D_0016BD88[];
extern char D_0016BD78[];

void func_04DE08(struct O *o)
{
    char buf[16];
    float t = o->t + 1.0f;
    o->t = t;
    if (t >= (5.333333492279053f / STEP) && t <= (13.333333015441895f / STEP)) {
        func_0FE030(buf, o, D_0016BD88);
        func_04DCD0(buf, 2, 1, 2.0f, 1.0f, o->sub, o->v59c, 0);
    }
    if (o->t >= (5.333333492279053f / STEP) && o->t <= (13.333333015441895f / STEP)) {
        func_0FE030(buf, o, D_0016BD78);
        func_04DCD0(buf, 2, 1, 1.0f, 1.0f, o->sub, o->v59c, 0);
    }
}
