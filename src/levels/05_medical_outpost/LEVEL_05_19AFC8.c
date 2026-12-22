/* RAC5 role
 * Symbol: func_19AFC8
 * Name: ComputeShapeBounds
 * Kind: descriptive
 * Subsystem: Collision / Object bounds
 * Confidence: medium
 * Behavior: Writes the smallest and largest corner of an object and returns
 *   1. Without a shape it copies two fixed corners. Otherwise it takes the
 *   bounds of the oriented box of the shape and widens them on all sides by
 *   the distance between the object position and its fetched centre point.
 * Evidence: func_082AC0 converts an oriented box to axis-aligned corners and
 *   func_07FBB8 writes the midpoint of two fetched points. The body is reached
 *   only through a pointer, so its class is not known. The fixed corners at
 *   D_00212E28 and D_00212E38 are (-35, 36, 66) and (0, 51, 102).
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x19AFC8; one complete USA placement
 */

/* LEVEL_05.REL:0x19AFC8 */
typedef struct {
    int f_00;
    float *box_04;
} Shape;

typedef struct {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x18];
    Shape *shape_54;
} Obj;

extern float D_00212E28[];
extern float D_00212E38[];
extern float sqrtf(float x);
extern void func_07FBB8(float *out, void *source);
extern void func_082AC0(float *box, float *min, float *max);

static __inline__ void Subtract(float *a, const float *b)
{
    a[0] -= b[0];
    a[1] -= b[1];
    a[2] -= b[2];
}

int func_19AFC8(float *min, float *max, Obj *o)
{
    Shape *shape = o->shape_54;
    float center[3];
    float distance;

    if (shape->box_04 == 0) {
        min[0] = D_00212E28[0];
        min[1] = D_00212E28[1];
        min[2] = D_00212E28[2];
        max[0] = D_00212E38[0];
        max[1] = D_00212E38[1];
        max[2] = D_00212E38[2];
        return 1;
    }
    func_07FBB8(center, o);
    Subtract(center, o->pos);
    distance = sqrtf(center[0] * center[0] + center[1] * center[1] + center[2] * center[2]);
    func_082AC0(shape->box_04, min, max);
    min[0] -= distance;
    min[1] -= distance;
    min[2] -= distance;
    max[0] += distance;
    max[1] += distance;
    max[2] += distance;
    return 1;
}
