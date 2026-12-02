/*
 * Builds quadratic parameters and chooses a signed turn from the doubled
 * axis.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x113928. gnu-ee-trial-divpad with
 * gnu-ee-trial (-quiet -O2 -G0) linked 304 of 304 body bytes at each
 * placement, with 44 differing words and the first at +0x8.
 *
 * Reopen with a shared vector helper that reproduces the interleaved pre-sqrt
 * sequence and measures the sign and reciprocal lifetimes after the call.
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
    float turns;
    char pad_20[8];
    float span_scale;
    float length;
    Vec3 doubled_axis;
    float reciprocal;
    float factor;
    float rotation;
} Obj;

extern float sqrtf(float);
extern void func_0E5A10(float *scale, float *factor, float length, float parameter_14, float parameter_18);

void func_113928(Obj *object)
{
    Vec3 axis;
    float length;
    float scale;
    float factor;
    float direction;
    float reciprocal;

    object->span_scale = (object->far_value - object->near_value) * 4.656612873077393e-10f;
    axis.x = object->axis.x + object->axis.x;
    axis.y = object->axis.y + object->axis.y;
    axis.z = object->axis.z + object->axis.z;
    length = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    func_0E5A10(&scale, &factor, length, object->parameter_14, object->parameter_18);

    reciprocal = 1.0f / scale;
    direction = axis.x < 0.0f ? -1.0f : 1.0f;
    object->length = length;
    object->doubled_axis = axis;
    object->reciprocal = reciprocal;
    object->factor = factor;
    object->rotation = direction * -6.2831855f * object->turns;
}
