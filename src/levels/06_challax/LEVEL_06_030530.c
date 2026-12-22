/* RAC5 role
 * Symbol: func_030530
 * Name: ApplyContactShapes
 * Kind: descriptive
 * Subsystem: Collision / Contacts
 * Confidence: medium
 * Behavior: Walks the shape list of a set. For a kind 2 shape that contains
 *   the position it replaces the direction vector with a unit vector
 *   perpendicular to the offset from the shape center, on the side the
 *   direction already points to, and clears the height component. Kind 0
 *   shapes are handled by func_030240; any other kind stops the walk. Returns
 *   0 when an unknown kind is met, otherwise 1.
 * Evidence: The kind byte selects between the two paths, func_07DC58 tests
 *   the position against the shape, and the normalized perpendicular is chosen
 *   by the sign of its dot product with the input vector. The role of the last
 *   argument, only forwarded to func_030240, is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x030530; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x030530 */
typedef struct {
    char pad0[0x34];
    float x;
    char pad1[0x4];
    float z;
    char pad2[0x48];
    unsigned char kind;
} Shape;

typedef struct {
    char pad0[0x45];
    unsigned char count;
    char pad1[0xE];
    Shape **list;
} ShapeSet;

extern float sqrtf(float x);
extern int func_07DC58(Shape *shape, float *x, float *z);
extern void func_030240(Shape *shape, float *out, float *pos, float *previous);

int func_030530(ShapeSet *set, float *out, float *pos, float *previous)
{
    unsigned int i;
    unsigned int n = set->count;
    Shape **slot;
    Shape *shape;
    float d[2];
    float v[2];
    float len2;
    float dot;
    float one;

    for (i = 0; i < n; i++) {
        slot = set->list;
        slot += i;
        shape = *slot;
        if (shape != 0) {
            if (shape->kind == 2) {
                if ((unsigned char)func_07DC58(shape, pos, pos + 2)) {
                    one = 1.0f;
                    d[0] = pos[0] - shape->x;
                    d[1] = pos[2] - shape->z;
                    v[0] = d[1];
                    v[1] = -d[0];
                    len2 = v[0] * v[0] + v[1] * v[1];
                    if (!(len2 < 2.384185791015625e-07f)) {
                        len2 = one / sqrtf(len2);
                        v[0] = len2 * v[0];
                        v[1] = len2 * v[1];
                    }
                    dot = v[0] * out[0] + v[1] * out[2];
                    if (dot < 0.0f) {
                        out[0] = -v[0];
                        out[2] = -v[1];
                    } else {
                        out[0] = v[0];
                        out[2] = v[1];
                    }
                    out[1] = 0.0f;
                }
            } else if (shape->kind != 0) {
                return 0;
            } else {
                func_030240(shape, out, pos, previous);
            }
        }
    }
    return 1;
}
