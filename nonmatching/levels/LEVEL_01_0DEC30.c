/* USA LEVEL_01.REL:0x0DEC30. Measured with gnu-ee-trial-divpad.
 * Linked 464 of 488 bytes with 109 differing words.
 * First difference at +0x24.
 * Reopen after recovering the transformed vector stack lifetimes and the square-root call placement.
 */
struct PointVector {
    float x;
    float y;
    float z;
};

struct PointScale {
    char pad[0x28];
    struct PointVector scale;
};

struct PointMatrix {
    float row[4][4];
};

extern float sqrtf(float value);

void func_0DEC30(struct PointVector *out, const struct PointScale *object,
                const struct PointMatrix *target, const struct PointMatrix *matrix,
                float radius)
{
    const struct PointVector *scale = &object->scale;
    const float *axis_x = matrix->row[0];
    const float *axis_y = matrix->row[1];
    const float *axis_z = matrix->row[2];
    const float *translation = matrix->row[3];
    struct PointVector step;

    step.x = scale->x * axis_x[0];
    step.y = scale->x * axis_x[1];
    step.z = scale->x * axis_x[2];
    out->x = translation[0] + step.x;
    out->y = translation[1] + step.y;
    out->z = translation[2] + step.z;

    step.x = scale->y * axis_y[0];
    step.y = scale->y * axis_y[1];
    step.z = scale->y * axis_y[2];
    out->x += step.x;
    out->y += step.y;
    out->z += step.z;

    step.x = scale->z * axis_z[0];
    step.y = scale->z * axis_z[1];
    step.z = scale->z * axis_z[2];
    out->x += step.x;
    out->y += step.y;
    out->z += step.z;

    if (target != 0) {
        const float *position = target->row[3];
        float length_squared;
        float half_radius = radius * 0.5f;

        step.x = position[0] - out->x;
        step.y = position[1] - out->y;
        step.z = position[2] - out->z;
        length_squared = (step.x * step.x + step.y * step.y) + step.z * step.z;
        if (!(length_squared < 2.3841858e-07f)) {
            float fraction = half_radius / sqrtf(length_squared);

            step.x *= fraction;
            step.y *= fraction;
            step.z *= fraction;
        }
        out->x += step.x;
        out->y += step.y;
        out->z += step.z;
    }
}
