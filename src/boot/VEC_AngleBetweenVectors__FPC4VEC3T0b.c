/* RAC5 role
 * Symbol: VEC_AngleBetweenVectors__FPC4VEC3T0b
 * Name: VEC_AngleBetweenVectors
 * Kind: recovered
 * Subsystem: Math / Vectors
 * Confidence: high
 * Behavior: Returns the angle in radians between two three-component
 *   vectors. Unless the third argument says that they are already normalized,
 *   the dot product is divided by the product of their lengths, and a vector
 *   of almost zero length gives 0. A cosine of at least 0.9995 gives 0 and one
 *   of at most -0.9995 gives pi.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. The result comes from acosf of the dot product, and the length test
 *   uses the squared lengths with a limit of 2.38e-7.
 * Scope: SCUS_976.15, BOOT 0x01E76450, one placement
 */

/* USA boot 0x01E76450, 316 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float acosf(float value);
extern float sqrtf(float value);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized)
{
    float dot = Dot(a, b);

    if (!normalized) {
        float lengthA = Dot(a, a);
        float lengthB = Dot(b, b);
        float length;

        if (lengthA < 2.384185791015625e-7f || lengthB < 2.384185791015625e-7f)
            return 0.0f;
        length = Sqrt(lengthA * lengthB);
        dot *= 1.0f / length;
    }
    if (dot >= 0.99951171875f)
        return 0.0f;
    if (dot <= -0.99951171875f)
        return 3.1415927410125732f;
    return acosf(dot);
}
