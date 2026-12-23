/* RAC5 role
 * Symbol: func_1D5D60
 * Name: PushPointOutOfBoxes
 * Kind: descriptive
 * Subsystem: Collision / Boxes
 * Confidence: medium
 * Behavior: For each child box of the object the point is brought into the
 *   local space of the box, whose matrix comes from an optional callback or
 *   from the child itself. For x and z it computes how far the point must move
 *   to leave the box (half size minus coordinate, clamped at zero). When both
 *   distances are larger than 0.00001 the point is moved along the axis with
 *   the smaller distance and transformed back into the caller vector.
 * Evidence: func_132058 is the accepted matrix by vector routine and
 *   func_133128 subtracts the translation row and multiplies by the axes,
 *   which is the inverse transform. The purpose of the fourth argument of
 *   func_133128 (always 0 here) is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D5D60; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D5D60 */
extern float fabsf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct Obj Obj;

typedef struct {
    char pad_00[0x0C];
    void (*get_matrix)(Obj *obj, Matrix *out);
    float half_x;
    float half_z;
} Box;

typedef struct {
    Box *box;
} BoxHolder;

typedef struct {
    char pad_00[0x47];
    unsigned char count;
} BoxSet;

struct Obj {
    Matrix matrix;
    char pad_40[0x14];
    Obj **children;
    void *data;
};

extern void func_133128(Vec3 *out, Matrix *matrix, Vec3 *point, int unused);
extern void func_132058(Vec3 *out, Matrix *matrix, Vec3 *point);

static __inline__ float *MaxFloat(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float *MinFloat(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ long long IsNearZero(float value)
{
    unsigned char result = fabsf(value) <= 9.999999747378752e-06f;

    return result;
}

static __inline__ void ToLocal(Vec3 *out, Matrix *matrix, Vec3 *point)
{
    func_133128(out, matrix, point, 0);
}

void func_1D5D60(Obj *obj, Vec3 *point)
{
    BoxSet *set;
    Obj **children;
    Obj *child;
    Box *box;
    Matrix *matrix;
    unsigned int i;
    Matrix buffer;
    Vec3 local;
    Vec3 *moved;
    float push_x;
    float push_z;

    set = (BoxSet *)obj->data;
    children = obj->children;
    for (i = 0; i < set->count; i++) {
        child = children[i];
        box = ((BoxHolder *)child->data)->box;
        matrix = &child->matrix;
        if (box->get_matrix) {
            matrix = &buffer;
            box->get_matrix(child, &buffer);
        }
        ToLocal(&local, matrix, point);
        moved = &local;
        push_x = 0.0f; /* FAKEMATCH: the value is set again before it is read; it only changes the order of the code around it; without it 12 of 129 words differ */
        if (local.x > 0.0f) {
            float depth;
            float zero;

            depth = box->half_x - local.x;
            zero = 0.0f;
            push_x = *MaxFloat(&depth, &zero);
        } else {
            float depth;
            float zero;

            depth = -box->half_x - local.x;
            zero = 0.0f;
            push_x = *MinFloat(&depth, &zero);
        }
        push_z = 0.0f; /* FAKEMATCH: the value is set again before it is read; it only changes the order of the code around it; without it the code is 4 bytes longer */
        if (local.z > 0.0f) {
            float depth;
            float zero;

            depth = box->half_z - local.z;
            zero = 0.0f;
            push_z = *MaxFloat(&depth, &zero);
        } else {
            float depth;
            float zero;

            depth = -box->half_z - local.z;
            zero = 0.0f;
            push_z = *MinFloat(&depth, &zero);
        }
        if (IsNearZero(push_x) || IsNearZero(push_z)) {
            continue;
        }
        if (fabsf(push_z) < fabsf(push_x)) {
            local.x += push_x;
        } else {
            local.z += push_z;
        }
        func_132058(point, matrix, moved);
    }
}
