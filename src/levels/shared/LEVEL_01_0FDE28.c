/* Prepare the scalar and color interpolation state for an effect. */
struct ColorEnvelope {
    float duration;
    float scalar_end;
    float scalar_start;
    unsigned int color_end;
    unsigned int color_start;
    char pad_14[4];
    float elapsed;
    float inverse_duration;
    float base_scalar;
    float scalar_delta;
    float base_r;
    float delta_r;
    float base_g;
    float delta_g;
    float base_b;
    float delta_b;
    float delta_a;
    float inverse_remaining;
};

extern float fabsf(float value);

void func_0FDE28(void *record)
{
    struct ColorEnvelope *envelope = record;
    float inverse_duration = 1.0f / envelope->duration;
    float end_r = (float)(envelope->color_end & 0xffu);
    float end_g = (float)((envelope->color_end >> 8) & 0xffu);
    float end_b = (float)((envelope->color_end >> 16) & 0xffu);
    float end_a = (float)((envelope->color_end >> 24) & 0xffu);
    float start_r = (float)(envelope->color_start & 0xffu);
    float start_g = (float)((envelope->color_start >> 8) & 0xffu);
    float start_b = (float)((envelope->color_start >> 16) & 0xffu);
    float remaining = 1.0f - envelope->elapsed * inverse_duration;

    envelope->inverse_duration = inverse_duration;
    envelope->base_scalar = envelope->scalar_start;
    envelope->scalar_delta = envelope->scalar_end - envelope->scalar_start;
    envelope->base_r = start_r;
    envelope->delta_r = end_r - start_r;
    envelope->base_g = start_g;
    envelope->delta_g = end_g - start_g;
    envelope->base_b = start_b;
    envelope->delta_b = end_b - start_b;
    envelope->delta_a = end_a - 0.0f;
    envelope->inverse_remaining =
        1.0f / ((remaining + 0.01f + fabsf(0.01f - remaining)) * 0.5f);
}
