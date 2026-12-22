/* RAC5 role
 * Symbol: func_133BA8
 * Name: SweepSphereAgainstTargets
 * Kind: descriptive
 * Subsystem: Giant Clank / Collision
 * Confidence: high
 * Behavior: Sweeps a sphere along a direction against a list of targets.
 *   Targets with flag 2 are tested with the class test method, or with the
 *   plain sphere test func_0E29F0 when the class has none, and each hit
 *   shortens the limit and becomes the best object. When something was hit it
 *   stores the final limit and calls the class act method of the best object;
 *   then it calls act on every target without flag 2 whose optional filter
 *   accepts the sweep. It returns the best object or 0.
 * Evidence: func_0E29F0 receives the limit by address, the contact point,
 *   the normal, the target center and both radii. The class slots at 0, 0x10
 *   and 0x20 are called with the arguments described; the purpose of the
 *   context pointer passed to act is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x133BA8, LEVEL_21.REL + 0x133BA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x133BA8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

struct Obj;

typedef struct Cls {
    void (*act)(struct Obj *self, Vec3 *origin, Vec3 *dir, const void *context);
    char pad04[0xC];
    int (*filter)(struct Obj *self, Vec3 *origin, Vec3 *dir, float limit, float radius);
    char pad14[0xC];
    int (*test)(float *limit_out, Vec3 *hit, Vec3 *normal, struct Obj *self, Vec3 *origin, Vec3 *dir, float limit, float radius);
} Cls;

typedef struct Obj {
    Cls *cls;
} Obj;

typedef struct Target {
    Vec3 center;
    float radius;
    unsigned int flags;
    Obj *obj;
} Target;

extern int func_0E29F0(float *tOut, Vec3 *hit, Vec3 *normal, Vec3 *origin, Vec3 *dir, float tMax,
                       Vec3 *center, float sphereRadius, float radius);

Obj *func_133BA8(float *out, Vec3 *hit, Vec3 *normal, Vec3 *origin, Vec3 *dir, float limit, float radius,
                 const void *context, Target **list, int count)
{
    Obj *best = 0;
    Target **p;
    Target **end = list + count;
    Target **q;
    Target **stop;

    for (p = list; p != end; p++) {
        Target *t = *p;
        Obj *o = t->obj;
        Cls *cls = o->cls;

        if (t->flags & 2) {
            if (cls->test != 0) {
                if (cls->test(&limit, hit, normal, o, origin, dir, limit, radius))
                    best = o;
            } else {
                if (func_0E29F0(&limit, hit, normal, origin, dir, limit, &t->center, radius, t->radius))
                    best = o;
            }
        }
    }
    if (best != 0) {
        *out = limit;
        if (best->cls->act != 0)
            best->cls->act(best, origin, dir, context);
    }
    for (q = list, stop = list + count; q != stop; q++) {
        Target *t = *q;
        Obj *o = t->obj;
        Cls *cls = o->cls;
        void (*act)(Obj *self, Vec3 *origin, Vec3 *dir, const void *context);

        if (t->flags & 2)
            continue;
        act = cls->act;
        if (act == 0)
            continue;
        if (cls->filter != 0 && cls->filter(o, origin, dir, limit, radius) == 0)
            continue;
        act(o, origin, dir, context);
    }
    return best;
}
