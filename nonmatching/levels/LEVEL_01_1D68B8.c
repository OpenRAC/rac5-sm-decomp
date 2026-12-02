/* Retained reconstruction for LEVEL_01.REL [0x1D68B8, 0x1D6BC4).
 *
 * The gnu-ee-trial-divpad SN link emitted 760 of 780 bytes. 164 words differ. First
 * difference +0x54.
 *
 * Four pointer arguments plus step in f12. Small squared lengths skip normalization and
 * phase wraps at most once.
 *
 * Recover the float local liveness through sqrtf, sinf and cosf and resolve the moved
 * default vector.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float phase, scale, cap, base;
} OffsetParams;

extern Vec3 D_00217E58;
extern float sqrtf(float);
extern float sinf(float);
extern float cosf(float);

void func_1D68B8(Vec3 *position, const Vec3 *vector, const Vec3 *axes,
                 const OffsetParams *params, float step)
{
    Vec3 offset, unit;
    float length_squared, length, excess;
    float phase, amplitude;
    const float period = 6.28318548f;

    offset.x = D_00217E58.x;
    offset.y = D_00217E58.y;
    offset.z = D_00217E58.z;
    unit.x = vector->x;
    unit.y = vector->y;
    unit.z = vector->z;
    length_squared = (unit.x * unit.x + unit.y * unit.y) + unit.z * unit.z;
    length = 0.0f;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inverse;
        length = sqrtf(length_squared);
        inverse = 1.0f / length;
        unit.x *= inverse;
        unit.y *= inverse;
        unit.z *= inverse;
    }

    excess = length * params->scale - params->base;
    if (!(__builtin_fabsf(length) <= 0.00001f) && excess > 0.0f) {
        if (excess > params->cap)
            excess = params->cap;
        amplitude = ((-excess * step) * step) * 4.0f;
        offset.x += unit.x * amplitude;
        offset.y += unit.y * amplitude;
        offset.z += unit.z * amplitude;
    }

    phase = step + params->phase;
    if (phase < 0.0f)
        phase = period - (0.0f - phase);
    else if (phase > period)
        phase = (phase - period) + 0.0f;

    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;

    amplitude = (sinf(phase * 4.0f) * 0.3f) * step;
    position->x += axes[1].x * amplitude;
    position->y += axes[1].y * amplitude;
    position->z += axes[1].z * amplitude;

    amplitude = (cosf(phase + phase) * 0.3f) * step;
    position->x += axes[0].x * amplitude;
    position->y += axes[0].y * amplitude;
    position->z += axes[0].z * amplitude;
}
