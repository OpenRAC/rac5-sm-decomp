/* RAC5 role
 * Symbol: radcos
 * Name: radcos
 * Kind: recovered
 * Subsystem: RAD math / Trigonometry
 * Confidence: high
 * Behavior: Returns the cosine of an angle in radians. It takes the absolute
 *   value, reduces values above one turn by whole turns with a bit-level
 *   floor, and passes the rest to the evaluation for one turn.
 * Evidence: The boot symbol table names this address and radcos_no_clamp.
 *   The constants are two pi and its reciprocal. The caller func_01EB9760
 *   builds a table with radcos and radsin.
 * Scope: SCUS_976.15, BOOT 0x01EB0C98, one placement
 */

/* USA boot 0x01EB0C98, 272 bytes. */
typedef union {
    float f;
    int i;
} FloatBits;

extern float radcos_no_clamp(float angle);

static inline float Floor(float value)
{
    FloatBits bits;
    int exponent;
    int shift;
    float result;

    bits.f = value;
    exponent = ((bits.i >> 23) & 0xFF) - 127;
    if (exponent < 0)
        return (bits.i & 0x80000000) && bits.i != 0x80000000 ? -1.0f : 0.0f;
    shift = 23 - exponent;
    if (shift <= 0)
        return value;
    bits.i &= 0xFFFFFFFF << shift;
    result = bits.f;
    if (value < 0.0f && result != value)
        result -= 1.0f;
    return result;
}

float radcos(float angle)
{
    if (angle < 0.0f)
        angle = -angle;
    if (angle > 6.2831854820251465f)
        angle -= Floor(angle * 0.15915493667125702f) * 6.2831854820251465f;
    return radcos_no_clamp(angle);
}
