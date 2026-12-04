/* USA LEVEL_01.REL:0x123A08, VEC_AngleBetweenVectors, 316-byte body.
 * The same arithmetic is retained in the USA boot source of this name.
 * Pinned GNU EE -O2 -G0 links 312 bytes at all 20 level placements.
 * First difference +0x34. A missing square-root delay word changes
 * the branch displacements and moves both named calls four bytes early.
 * The general divpad profile links 320 bytes, adding a division delay.
 * Reopen after qualifying square-root padding separately from division.
 * The 32-bit carrier represents the original C++ bool domain (0 or 1).
 */
typedef struct { float x, y, z; } VEC3;
typedef unsigned int VEC_BooleanCarrier;
typedef char VEC_BooleanCarrier_must_be_32_bits[
    sizeof(VEC_BooleanCarrier) == 4 ? 1 : -1];

extern float sqrtf(float);
extern float acosf(float);

float func_123A08(const VEC3 *a, const VEC3 *b,
                                       VEC_BooleanCarrier normalized) {
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    if (!normalized) {
        float length_a = a->x * a->x + a->y * a->y + a->z * a->z;
        float length_b = b->x * b->x + b->y * b->y + b->z * b->z;
        if (length_a < 2.384185791015625e-7f || length_b < 2.384185791015625e-7f)
            return 0.0f;
        dot *= 1.0f / sqrtf(length_a * length_b);
    }
    if (dot >= 0.99951171875f)
        return 0.0f;
    if (dot <= -0.99951171875f)
        return 3.1415927410125732421875f;
    return acosf(dot);
}
