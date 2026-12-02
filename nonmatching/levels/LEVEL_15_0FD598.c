/*
 * 588 of 644 bytes, 156 differing words from +0x00.
 * Reopen by recovering both distance calculations and the live values across each conditional sqrtf call.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 rows[3];
    Vec3 translation;
} Transform;

typedef struct {
    unsigned char reserved_00[0x2c];
    float phaseMin;
    float phaseMax;
} PhasePreset;

typedef struct {
    float x, y;
    float cosStep, sinStep;
} Step;

typedef struct {
    PhasePreset *preset;
    Step terms[2];
    float countdown;
    float phase;
    float phaseStep;
    float angle;
} RingState;

extern void func_0FD428(RingState *state, PhasePreset *preset, float phaseMin,
                        float phaseMax);
extern void func_0ED250(Vec3 *first, Vec3 *second, const Vec3 *lhs, const Vec3 *rhs,
                        float sine, float cosine);
extern float sqrtf(float value);
extern float floorf(float value);
extern float cosf(float value);

void func_0FD598(Transform *out, RingState *state, float scale)
{
    PhasePreset *preset = state->preset;
    Step *term;
    float slope = 0.0f;
    float inverse;
    float countdown;

    for (term = state->terms; term != state->terms + 2; term++) {
        float x = term->x;
        float y = term->y;
        float nextY = term->cosStep * y + term->sinStep * x;

        term->y = nextY;
        term->x = term->cosStep * x - term->sinStep * y;
        slope += nextY;
    }

    slope *= scale;
    inverse = 1.0f / sqrtf(slope * slope + 1.0f);
    out->rows[1].x = slope * inverse;
    out->rows[1].y = inverse;
    out->rows[1].z = 0.0f;
    out->rows[0].x = inverse;
    out->rows[0].z = 0.0f;
    out->rows[2].x = 0.0f;
    out->rows[0].y = -out->rows[1].x;
    out->rows[2].y = 0.0f;
    out->rows[2].z = 1.0f;

    countdown = state->countdown - 1.0f;
    if (countdown < 0.0f) {
        float phase = state->phase - state->phaseStep;

        if (phase < 0.0f) {
            func_0FD428(state, preset, preset->phaseMin, preset->phaseMax);
        } else {
            float weight;
            float angle;
            float scaledAngle;
            float sine;
            float cosine;

            state->phase = phase;
            if (phase < 0.5f) {
                weight = (phase + phase) * phase;
            } else {
                float rest = 1.0f - phase;
                weight = 1.0f - (rest + rest) * rest;
            }
            angle = state->angle * weight;
            angle -= floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
            scaledAngle = angle * scale;
            cosine = cosf(scaledAngle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (scaledAngle < 0.0f)
                sine = -sine;
            func_0ED250(&out->rows[0], &out->rows[1],
                        &out->rows[0], &out->rows[1], sine, cosine);
        }
    } else {
        state->countdown = countdown;
    }

    out->translation.x = 0.0f;
    out->translation.z = 0.0f;
    out->translation.y = 0.0f;
}
