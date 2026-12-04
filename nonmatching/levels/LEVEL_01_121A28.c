/* Rotate a direction around an axis with the given axial component. */
typedef struct {
    float x, y, z;
} Vec3;

extern float cosf(float angle);
extern float sqrtf(float value);

void func_121A28(Vec3 *out, const Vec3 *axis, float axial, float angle)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);
    float x, y, z;
    float radial_sq, radial_scale;
    float side_x, side_y, side_z;

    if (angle < 0.0f)
        sine = -sine;

    z = axis->z;
    x = axis->x;
    y = axis->y;
    {
        float z_sq = z * z;
        float x_sq = x * x;
        radial_sq = x_sq + z_sq;
    }
    if (radial_sq > 2.384185791015625e-7f) {
        side_z = (sine * y) * z + cosine * x;
        side_x = (sine * x) * y - cosine * z;
        side_y = -sine * radial_sq;
    } else {
        float cosine_x = cosine * x;

        radial_sq = y * y + z * z;
        side_z = -sine * y - cosine_x * z;
        side_y = sine * z - cosine_x * y;
        side_x = cosine * radial_sq;
    }
    radial_scale = sqrtf((1.0f - axial * axial) / radial_sq);
    out->x = side_x * radial_scale + axial * x;
    out->z = side_z * radial_scale + axial * z;
    out->y = side_y * radial_scale + axial * y;
}
