/* RAC5 role
 * Symbol: func_1F4930
 * Name: GetForwardBox
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: low
 * Behavior: Prepares a query point of an object: the middle of its bounding
 *   box is written to the first output, and the box of the second output
 *   covers this point and a point two units further along the axis of the
 *   object. Returns 1, or 0 when the object has no bounds.
 * Evidence: func_08A488 writes the middle of the bounds and returns whether
 *   there are any, and func_12BAA0 grows a box so that it holds a point. The
 *   purpose of the query is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F4930, LEVEL_08.REL + 0x1F5088; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_08.REL:0x1F4930 */
struct Actor {
    char pad00[0x20];
    float d[3];
};

extern int func_08A488(float *a, struct Actor *o);
extern void func_12BAA0(float *a, float *out, float *v);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void MulAdd3(float *out, float *a, float *b, float t)
{
    out[0] = a[0] + b[0] * t;
    out[1] = a[1] + b[1] * t;
    out[2] = a[2] + b[2] * t;
}

int func_1F4930(float *a, float *out, struct Actor *o)
{
    float v[3];

    if (func_08A488(a, o) == 0) {
        return 0;
    }
    Copy3(out, a);
    MulAdd3(v, a, o->d, 2.0f);
    func_12BAA0(a, out, v);
    return 1;
}
