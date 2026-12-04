/*
 * USA LEVEL_01.REL 0x122260 through 0x12253C (exclusive).
 * Pinned -O2 -G0 isolated link: 708 of 732 bytes by size,
 * 149 differing words, first differing word at +0xC.
 * Use the first RNG/sample loop's counter and initialization shape to align
 * the surrounding cosf and sqrtf scheduling.
 */
/* Seeds a local float generator and emits four floats per sample. */
extern int rand(void);
extern float fabsf(float);
extern float floorf(float);
extern float cosf(float);
extern float sqrtf(float);

static __inline__ float step_seed(float seed)
{
    float quotient = (float)(int)(seed * 7.826379e-6f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_122260(float (*samples)[4], int count, float angle_min, float angle_max,
                 float radius_min, float radius_max)
{
    float angle_scale = (angle_max - angle_min) * 4.656612873077393e-10f;
    float radius_scale = (radius_max - radius_min) * 4.656612873077393e-10f;
    float seed = (float)rand();

    if (count > 0) {
        do {
            float azimuth = seed * 2.925836240174286e-9f + -3.1415927410125732f;
            float inclination;
            float sign;
            float radius;
            float azimuth_cos, azimuth_sin;
            float inclination_cos, inclination_sin;

            seed = step_seed(seed);
            inclination = angle_min + angle_scale * seed;
            seed = step_seed(seed);
            sign = seed * 4.656612873077393e-10f + 0.5f;
            seed = step_seed(seed);
            sign = floorf(sign);
            radius = radius_min + radius_scale * seed;
            inclination *= 1.0f - (sign + sign);

            azimuth_cos = cosf(azimuth);
            azimuth_sin = sqrtf(1.0f - azimuth_cos * azimuth_cos);
            if (azimuth < 0.0f)
                azimuth_sin = -azimuth_sin;

            inclination_cos = cosf(inclination);
            inclination_sin = sqrtf(1.0f - inclination_cos * inclination_cos);
            if (inclination < 0.0f)
                inclination_sin = -inclination_sin;

            (*samples)[3] = inclination_sin;
            (*samples)[2] = inclination_cos;
            (*samples)[1] = azimuth_sin * radius;
            (*samples)[0] = azimuth_cos * radius;
            ++samples;
        } while (--count != 0);
    }
}
