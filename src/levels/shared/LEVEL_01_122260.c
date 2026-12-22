/* RAC5 role
 * Symbol: func_122260
 * Name: FillRandomPolarSamples
 * Kind: descriptive
 * Subsystem: Math / Random
 * Confidence: high
 * Behavior: Fills an array of four-float samples. A generator seeded once
 *   from rand gives three numbers per sample: a direction in -pi to pi, an
 *   angle between the first two limits with a random sign, and a distance
 *   between the last two limits. Each entry stores the distance times the
 *   cosine and sine of the direction, then the cosine and sine of the angle.
 * Evidence: The step uses the constants 16807, 127773 and 2836 of the
 *   Park-Miller minimal standard generator, and the scale 4.656613e-10 is 1 /
 *   2^31. The sine is taken from the cosine with the sign of the angle. The
 *   use of the samples by callers is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x122260, LEVEL_02.REL + 0x1285A8,
 *   LEVEL_03.REL + 0x120608 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x122260 */
typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Sample;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float NextRandom(float seed)
{
    float quotient = (int)(seed * 7.826379e-6f);

    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void func_122260(Sample *out, int count, float angle_min, float angle_max, float distance_min, float distance_max)
{
    float angle_scale;
    float distance_scale;
    float seed;
    float direction;
    float angle;
    float distance;
    float sign;
    float turn;
    float first;
    float second;
    float third;
    float direction_cosine;
    float direction_sine;
    float cosine;
    float sine;
    int i;

    angle_scale = (angle_max - angle_min) * 4.656613e-10f;
    distance_scale = (distance_max - distance_min) * 4.656613e-10f;
    seed = rand();
    for (i = 0; i < count; i++) {
        direction = seed * 2.9258362e-9f + -3.1415927f;
        first = NextRandom(seed);
        angle = angle_min + angle_scale * first;
        second = NextRandom(first);
        third = NextRandom(second);
        sign = floorf(second * 4.656613e-10f + 0.5f);
        turn = angle * (1.0f - 2.0f * sign);
        distance = distance_min + distance_scale * third;
        seed = third;
        direction_cosine = cosf(direction);
        direction_sine = SineFromCosine(direction, direction_cosine);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        out[i].sine = sine;
        out[i].x = direction_cosine * distance;
        out[i].y = direction_sine * distance;
        out[i].cosine = cosine;
    }
}
