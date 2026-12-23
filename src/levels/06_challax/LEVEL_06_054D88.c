/* RAC5 role
 * Symbol: func_054D88
 * Name: HitObjectsInRange
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Hits the objects around a point. It collects up to 16 objects
 *   within the given radius and calls the reaction callback of the class of
 *   each one with the strength, two numbers, the point, the direction and a
 *   tag. A class key other than 0 limits the calls to objects of that class.
 * Evidence: func_01ABE8 collects the objects near a point within the radius
 *   that it gets as its float argument. LEVEL_01:0x058610 calls this function
 *   with the radii 2.0 and 1.0 while the player moves on a grind rail, and
 *   LEVEL_01:0x058A88 after a contact of the movement test. The meaning of the
 *   two numbers is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x054D88; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x054D88 */
struct Cls_0584D8 {
    char pad_00[0x20];
    void (*cb)(void *o, float f12, int a1, int a2, float *pos, float *dir, int t1);
    int id_24;
};

struct Obj_0584D8 {
    char pad_00[0x40];
    struct Cls_0584D8 *cls;
};

extern int func_01ABE8(void *buf, int n, float *pos, int a3, int t0, int t1, int t2, float radius);

static __inline__ void init4_0584D8(float *v, float *src, float w)
{
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = w;
}

void func_054D88(float *pos, int a1, int a2, float f12, float f13, float *dir, int t0, int t1)
{
    struct Obj_0584D8 *list[16];
    float p[4];
    float d[4];
    struct Obj_0584D8 **pp;
    struct Obj_0584D8 **end;
    struct Obj_0584D8 *o;
    struct Cls_0584D8 *c;

    end = list + func_01ABE8(list, 0x10, pos, 0x169, 0x101, 0xAE3E, 1, f12);
    init4_0584D8(p, pos, 1.0f);
    init4_0584D8(d, dir, 0.0f);
    for (pp = list; pp != end; pp++) {
        o = *pp;
        c = o->cls;
        if (t1 == 0 || c->id_24 == t1) {
            c->cb(o, f13, a1, a2, p, d, t0);
        }
    }
}
