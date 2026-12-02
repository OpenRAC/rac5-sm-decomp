/* Advances the three damped offsets and builds an orientation basis.
 *
 * Isolated SN link: 464/484 bytes, first difference at +0x0.
 * Recover the vector temporaries and compare the inline square-root result registers before selecting a padding route.
 */
typedef struct {
    float gain, angle_scale;
    float coupling, decay;
} MotionConfig;

typedef struct {
    MotionConfig *config;
    float offset[3];
    float drift[3];
    float center[3];
} MotionState;

typedef struct {
    float side[3];
    float up[3];
    float direction[3];
    float translation[3];
} Basis;

extern float asinf(float value);
extern float cosf(float value);
extern void func_0EBC60(float *side, float *up, float *direction,
                        float *reference);

void func_0FDCB8(Basis *out, MotionState *state, float dt)
{
    MotionConfig *config = state->config;
    float direction[4];
    float reference[4];
    float length, inv_length, gain, angle;
    int i;

    for (i = 0; i < 3; ++i) {
        float offset = state->offset[i] - state->center[i];
        float drift = state->drift[i] + offset * config->coupling;

        drift *= config->decay;
        offset = drift + offset * config->decay;
        state->offset[i] = offset + state->center[i];
        state->drift[i] = drift - offset * config->coupling;
    }

    gain = config->gain * dt;
    direction[0] = gain * state->offset[0];
    direction[1] = gain * state->offset[1];
    direction[2] = gain * state->offset[2] + 1.0f;
    length = __builtin_sqrtf(direction[0] * direction[0]
                           + direction[1] * direction[1]
                           + direction[2] * direction[2]);
    inv_length = 1.0f / length;
    direction[0] *= inv_length;
    direction[1] *= inv_length;
    direction[2] *= inv_length;

    angle = config->angle_scale * asinf(direction[0]);
    reference[1] = cosf(angle);
    reference[0] = __builtin_sqrtf(1.0f - reference[1] * reference[1]);
    if (angle < 0.0f)
        reference[0] = -reference[0];
    reference[2] = 0.0f;

    func_0EBC60(out->side, out->up, direction, reference);
    out->direction[0] = direction[0];
    out->direction[1] = direction[1];
    out->direction[2] = direction[2];
    out->translation[0] = 0.0f;
    out->translation[2] = 0.0f;
    out->translation[1] = 0.0f;
}
