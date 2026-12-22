/* RAC5 role
 * Symbol: func_123A08
 * Name: AngleBetweenVectors
 * Kind: descriptive
 * Subsystem: Vector math
 * Confidence: high
 * Behavior: Returns the angle between two vectors in radians. Unless the
 *   caller says that they are normalized, it divides the dot product by the
 *   lengths and returns 0 when either squared length is almost zero. Cosines
 *   within 1/2048 of 1 or -1 give exactly 0 or pi.
 * Evidence: The result comes from acosf of the dot product. The boot has the
 *   same body under the symbol VEC_AngleBetweenVectors, whose third parameter
 *   is a bool.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x123A08, LEVEL_02.REL + 0x129CE8,
 *   LEVEL_03.REL + 0x121D48 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x123A08 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float sqrtf(float x);
extern float acosf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float func_123A08(const Vec3 *a, const Vec3 *b, int normalized)
{
    float dot = Dot(a, b);

    if (!normalized) {
        float length_a = Dot(a, a);
        float length_b = Dot(b, b);

        if (length_a < 2.3841858e-07f || length_b < 2.3841858e-07f)
            return 0.0f;
        dot *= 1.0f / Sqrt(length_a * length_b);
    }
    if (dot >= 0.99951172f)
        return 0.0f;
    if (dot <= -0.99951172f)
        return 3.1415927f;
    return acosf(dot);
}
