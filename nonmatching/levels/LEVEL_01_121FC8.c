/* The divpad build produces 624 of 628 bytes with 43 differing words from
 * 0x1C and retains all six named import sites. Reopen with evidence for the
 * lifetime of the sampled values and the original sign and range expressions. */
extern int rand(void);
extern float floorf(float value);
extern float cosf(float value);
extern float sqrtf(float value);

static __inline__ float advance_sample(float sample)
{
    float quotient = (float)(int)(sample * 7.826379260222893e-06f);
    return __builtin_fabsf((sample - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_121FC8(float *position, float *rotation, float radius_min, float radius_max,
                 float angle_min, float angle_max)
{
    float sample = (float)rand();
    float heading = sample * (3.1415927f / 1073741824.0f) + (-3.1415927f);
    float angle;
    float radius;
    float heading_cos;
    float heading_sin;
    float rotation_cos;
    float rotation_sin;

    sample = advance_sample(sample);
    angle = angle_min + (angle_max - angle_min) * (sample * 4.656612873077393e-10f);
    sample = advance_sample(sample);
    radius = radius_min + (radius_max - radius_min) * (sample * 4.656612873077393e-10f);
    sample = advance_sample(sample);
    angle *= 1.0f - 2.0f * floorf(sample * 4.656612873077393e-10f + 0.5f);

    heading_cos = cosf(heading);
    heading_sin = sqrtf(1.0f - heading_cos * heading_cos);
    if (heading < 0.0f)
        heading_sin = -heading_sin;

    rotation_cos = cosf(angle);
    rotation_sin = sqrtf(1.0f - rotation_cos * rotation_cos);
    if (angle < 0.0f)
        rotation_sin = -rotation_sin;

    rotation[0] = rotation_cos;
    rotation[1] = rotation_sin;
    position[1] = heading_sin * radius;
    position[0] = heading_cos * radius;
}
