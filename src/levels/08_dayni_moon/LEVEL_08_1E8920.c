/* RAC5 role
 * Symbol: func_1E8920
 * Name: SelectStateByDistance
 * Kind: descriptive
 * Subsystem: Object behavior / State selection
 * Confidence: high
 * Behavior: Returns state 12 when the busy word is set, and state 3 while
 *   the counter is below 30 or the global object is outside the optional
 *   volume. Otherwise returns 6 from 5 units away, 5 from 3 units away and 3
 *   when closer.
 * Evidence: func_08C780 is a point-in-volume test. The squared ground-plane
 *   distance is compared with 25 and 9. The names of the returned states are
 *   not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E8920; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E8920 */
struct A {
    char pad[0x38];
    int busy;
    char pad3c[8];
    void *target;
};
struct B {
    char pad[0x16C];
    unsigned int val;
};
struct Obj {
    char pad[0x30];
    float x;
    char pad34[4];
    float z;
    char pad3c[0x18];
    struct A *a;
    struct B *b;
};
struct Pt {
    float x;
    float y;
    float z;
};
struct G {
    char pad[0x30];
    struct Pt pos;
};
extern struct G D_002843D0;
extern int func_08C780(void *t, struct Pt *p);

int func_1E8920(struct Obj *o)
{
    struct A *a = o->a;
    struct B *bb = o->b;
    struct G *g;
    struct Pt *p;
    float dx, dz, d;
    if (a->busy != 0) {
        return 12;
    }
    if (bb->val < 30) {
        return 3;
    }
    g = &D_002843D0;
    p = &g->pos;
    if (a->target != 0) {
        if (func_08C780(a->target, p) == 0) {
            return 3;
        }
    }
    dx = o->x - p->x;
    dz = o->z - p->z;
    d = dx * dx + dz * dz;
    if (d >= 25.0f) {
        return 6;
    }
    if (d >= 9.0f) {
        return 5;
    }
    return 3;
}
