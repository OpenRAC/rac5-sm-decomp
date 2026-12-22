/* RAC5 role
 * Symbol: func_0315C0
 * Name: ComputeObjectBounds
 * Kind: descriptive
 * Subsystem: Collision / Object bounds
 * Confidence: high
 * Behavior: Computes the smallest and largest corner of an object. It takes
 *   the bounds of the oriented box of the shape, extends them by every point
 *   of an optional group, and widens them on all sides by the distance between
 *   the object position and its fetched centre point. Returns 0 when the shape
 *   has no box or no centre point is found, otherwise 1.
 * Evidence: func_085168 converts an oriented box to axis-aligned corners,
 *   func_11B168 extends corners by a point and func_0824E8 writes the midpoint
 *   of two fetched points. The meaning of the point group is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0315C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0315C0 */
typedef struct {
    char pad_00[4];
    float (*points_04)[4];
    char pad_08[0xC];
    unsigned short count_14;
} PointGroup;

typedef struct {
    char pad_00[0x10];
    float *box_10;
} Shape;

typedef struct {
    char pad_00[0x30];
    float pos[3];
} Obj;

extern float sqrtf(float x);
extern void func_0824E8(float *out, void *source);
extern void func_085168(float *box, float *min, float *max);
extern void func_11B168(float *minimum, float *maximum, const float *point);

static __inline__ void Subtract(float *d, const float *s)
{
    d[0] -= s[0];
    d[1] -= s[1];
    d[2] -= s[2];
}

int func_0315C0(float *min, float *max, Obj *o, Shape *shape, PointGroup *group)
{
    float center[3];
    float distance;
    unsigned int i;

    if (shape->box_10 == 0)
        return 0;
    if (((long long (*)(float *out, void *source))func_0824E8)(center, o) == 0)
        return 0;
    Subtract(center, o->pos);
    distance = sqrtf(center[0] * center[0] + center[1] * center[1] + center[2] * center[2]);
    func_085168(shape->box_10, min, max);
    if (group != 0) {
        for (i = 0; i < group->count_14; i++) {
            func_11B168(min, max, group->points_04[i]);
        }
    }
    min[0] -= distance;
    min[1] -= distance;
    min[2] -= distance;
    max[0] += distance;
    max[1] += distance;
    max[2] += distance;
    return 1;
}
