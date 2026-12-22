/* RAC5 role
 * Symbol: func_143B90
 * Name: BuildAndTransformProbePoints
 * Kind: descriptive
 * Subsystem: Vector math / Transform
 * Confidence: medium
 * Behavior: Copies a fixed four-float template into one local point, or into
 *   two points moved by +0.2 and -0.2 in z when a lookup keyed by the owner
 *   succeeds. Each point is transformed by the matrix of the state record
 *   (mode 1 with a matrix present) or by the matrix at the start of the
 *   object, and written to the output array. The number of points is stored
 *   through the count pointer when it is not null.
 * Evidence: func_121BA8 multiplies a 4x4 matrix by a four-float vector;
 *   func_023C30(2, 1, selector) decides between one and two points taken from
 *   D_0020B960. What the points are used for by the callers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x143B90; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x143B90 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xF8];
    int selector;
} Owner;

typedef struct {
    Owner *owner;
    char pad_04[0x08];
    void *matrix;
} State;

typedef struct {
    float matrix[16];
    char pad_40[0x18];
    State *state;
} Obj;

extern Vec4 D_0020B960;

int func_023C30(int first, int second, int third);
void func_121BA8(Vec4 *dst, void *matrix, Vec4 *src);

static __inline__ void CopyVec4(Vec4 *dst, Vec4 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    float w = src->w;

    dst->x = x;
    dst->y = y;
    dst->z = z;
    dst->w = w;
}

void func_143B90(Obj *obj, Vec4 *out, int *out_count, signed char mode)
{
    State *state = obj->state;
    Vec4 points[2];
    Vec4 *state_out;
    Vec4 *obj_out;
    Vec4 *state_in;
    Vec4 *obj_in;
    unsigned int count;
    unsigned int i;

    if (func_023C30(2, 1, state->owner->selector)) {
        count = 2;
        CopyVec4(&points[0], &D_0020B960);
        CopyVec4(&points[1], &D_0020B960);
        points[0].z += 0.2f;
        points[1].z -= 0.2f;
    } else {
        count = 1;
        CopyVec4(&points[0], &D_0020B960);
    }
    state_out = out;
    obj_out = out;
    state_in = points;
    obj_in = points;
    for (i = 0; i < count; i++) {
        if (mode == 1 && state->matrix != 0) {
            func_121BA8(&state_out[i], state->matrix, &state_in[i]);
        } else {
            func_121BA8(&obj_out[i], obj->matrix, &obj_in[i]);
        }
    }
    if (out_count != 0) {
        *out_count = count;
    }
}
