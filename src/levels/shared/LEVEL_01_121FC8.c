/* RAC5 role
 * Symbol: func_121FC8
 * Name: RandomRingPointAndAngle
 * Kind: descriptive
 * Subsystem: Math / Random
 * Confidence: high
 * Behavior: Draws one random number and derives three more from it with a
 *   floating-point generator step. Writes a point at a random heading and a
 *   random radius between the last two arguments to the first output, and the
 *   cosine and sine of a random angle between the angle limits, with a random
 *   sign, to the second output.
 * Evidence: The step constants 127773, 16807 and 2836 are those of the
 *   minimal standard generator, applied in floating point to the value of
 *   rand. Sines are obtained from sqrtf and take the sign of the angle. The
 *   callers were not examined.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x121FC8, LEVEL_02.REL + 0x128310,
 *   LEVEL_03.REL + 0x120370 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x121FC8 */
extern int rand(void);
extern float floorf(float value);
extern float cosf(float value);
extern float sqrtf(float value);

static __inline__ float NextSample(float sample)
{
    float quotient = (float)(int)(sample * 7.82637926e-06f);
    return __builtin_fabsf((sample - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SinFromCos(float angle, float c)
{
    float s;

    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    return s;
}

void func_121FC8(float *position, float *rotation, float angle_min, float angle_max, float radius_min, float radius_max)
{
    float sample = (float)rand();
    float heading = sample * (3.1415927f / 1073741824.0f) + (-3.1415927f);
    float angle;
    float radius;
    float spread;
    float heading_cos;
    float heading_sin;
    float rotation_cos;
    float rotation_sin;

    sample = NextSample(sample);
    radius = radius_min + (radius_max - radius_min) * (sample * 4.6566129e-10f);
    sample = NextSample(sample);
    spread = angle_min + (angle_max - angle_min) * (sample * 4.6566129e-10f);
    sample = NextSample(sample);
    angle = spread * (1.0f - 2.0f * floorf(sample * 4.6566129e-10f + 0.5f));

    heading_cos = cosf(heading);
    heading_sin = SinFromCos(heading, heading_cos);
    rotation_cos = cosf(angle);
    rotation_sin = SinFromCos(angle, rotation_cos);
    rotation[1] = rotation_sin;
    rotation[0] = rotation_cos;
    position[0] = heading_cos * radius;
    position[1] = heading_sin * radius;
}
