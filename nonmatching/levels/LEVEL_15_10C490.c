/*
 * Builds the doubled axis, length and quadratic parameters for the input
 * record.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x10C490. gnu-ee-trial-divpad with
 * gnu-ee-trial (-quiet -O2 -G0) linked 248 of 248 body bytes at each
 * placement, with 21 differing words and the first at +0x8.
 *
 * Reopen with a vector helper that accounts for interleaving the span store
 * with the component loads, while retaining the measured sqrtf site.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float near_value;
    float far_value;
    Vec3 axis;
    float parameter_14;
    float parameter_18;
    char pad_1C[0xC];
    float span_scale;
    float length;
    Vec3 doubled_axis;
    float reciprocal;
    float factor;
} Obj;

extern float sqrtf(float);
extern void func_0E5A10(float *scale, float *factor, float length, float parameter_14, float parameter_18);

void func_10C490(Obj *object)
{
    Vec3 axis;
    float length;
    float scale;
    float factor;

    object->span_scale = (object->far_value - object->near_value) * 4.656612873077393e-10f;
    axis.x = object->axis.x + object->axis.x;
    axis.y = object->axis.y + object->axis.y;
    axis.z = object->axis.z + object->axis.z;
    length = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    func_0E5A10(&scale, &factor, length, object->parameter_14, object->parameter_18);

    object->length = length;
    object->doubled_axis = axis;
    object->reciprocal = 1.0f / scale;
    object->factor = factor;
}
