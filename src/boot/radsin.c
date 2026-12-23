/* RAC5 role
 * Symbol: radsin
 * Name: radsin
 * Kind: recovered
 * Subsystem: RAD math / Trigonometry
 * Confidence: high
 * Behavior: Returns the sine of an angle in radians. An angle outside minus
 *   to plus one turn is first reduced by the rounded-down number of turns,
 *   computed on the bits of the float. The angle is then moved back by a
 *   quarter turn, made positive, brought back below one turn and passed to the
 *   cosine routine.
 * Evidence: The boot symbol table names this address and its callee
 *   radcos_no_clamp, whose source expects an angle from 0 to one turn. The
 *   constants are two pi, its reciprocal and half pi. An angle of exactly
 *   minus one turn or less keeps the rounding of the bit-level floor.
 * Scope: SCUS_976.15, BOOT 0x01EB09A8, one placement
 */

/* USA boot 0x01EB09A8, 344 bytes. */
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

    bits.f = value;
    exponent = ((bits.i >> 23) & 0xFF) - 127;
    if (exponent < 0) {
        float below;

        if ((bits.i & 0x80000000) && bits.i != 0x80000000)
            below = -1.0f;
        else
            below = 0.0f;
        return below;
    } else {
        float result = value;

        shift = 23 - exponent;
        if (shift > 0) {
            bits.i &= 0xFFFFFFFF << shift;
            result = bits.f;
            if (value < 0.0f && result != value)
                result -= 1.0f;
        }
        return result;
    }
}

float radsin(float angle)
{
    if (angle > 6.2831854820251465f || angle < -6.2831854820251465f)
        angle -= Floor(angle * 0.15915493667125702f) * 6.2831854820251465f;
    angle -= 1.5707963705062866f;
    if (angle < 0.0f)
        angle = -angle;
    if (angle > 6.2831854820251465f)
        angle -= 6.2831854820251465f;
    return radcos_no_clamp(angle);
}
