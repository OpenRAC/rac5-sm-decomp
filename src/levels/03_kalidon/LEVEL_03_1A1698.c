/* RAC5 role
 * Symbol: func_1A1698
 * Name: SelectPoseByPointSide
 * Kind: descriptive
 * Subsystem: Object animation / Pose selection
 * Confidence: medium
 * Behavior: Selects pose 0x15 or 0x16 from the sign of a planar test between
 *   the point and the object. When the selection differs from the current one,
 *   stops the object's sound handle and starts the new pose with a 0.125
 *   blend.
 * Evidence: The test is dz times the value at +0x20, minus dx, minus the
 *   value at +0x28. func_080918 stops a positional sound and func_07CB08
 *   starts the matching pose entry. The unusual unscaled terms are kept as
 *   compiled.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A1698; one complete USA placement
 */

/* LEVEL_03.REL:0x1A1698 */
struct V4 {
    float x;
    float y;
    float z;
    float w;
};
struct Sub {
    char pad[0x3C];
    void *res;
};
struct O {
    char pad[0x20];
    float n;
    char pad24[4];
    float k;
    char pad2c[4];
    float px;
    char pad34[4];
    float pz;
    char pad3c[0x18];
    struct Sub *sub;
};
extern int func_07CC20(struct O *o);
extern void func_080918(void *p);
extern void func_07CB08(struct O *o, int state, float x, float y, int a, int b);
extern struct V4 D_00230D68;

static __inline__ void SubXZ(struct V4 *d, float *a, float *b)
{
    d->x = a[0] - b[0];
    d->z = a[2] - b[2];
}

void func_1A1698(struct O *o, float *pt)
{
    struct V4 t;
    struct Sub *sub = o->sub;
    int cur = func_07CC20(o);
    int state = 0x15;
    float d;

    t.y = D_00230D68.y;
    t.z = D_00230D68.z;
    t.w = D_00230D68.w;
    SubXZ(&t, pt, &o->px);
    d = t.z * o->n - t.x - o->k;
    if (d < 0.0f) {
        state = 0x16;
    }
    if (cur == state) {
        return;
    }
    if (sub->res != 0) {
        func_080918(sub->res);
        sub->res = 0;
    }
    func_07CB08(o, state, 0.125f, 0.0f, 0, 1);
}
