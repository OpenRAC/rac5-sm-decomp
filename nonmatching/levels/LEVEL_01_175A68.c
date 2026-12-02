/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x175A68. 1264 of 1336 bytes, first differing word at +0x0. Reopen when the wrapped oscillator phases and three scalar calls can be scheduled against the retail stack frame. */
typedef struct {
    char pad00[4];
    float duration;
    float falloff;
    unsigned char pad0C;
    unsigned char mirrored;
    char pad0E[0x0A];
    float amplitude[3];
    float rotation[3];
    float scale;
} Config;

typedef struct {
    float transform[16];
    char pad40[0x14];
    Config *config;
    char pad58[0x18];
    float elapsed;
} Obj;

typedef struct {
    Obj *object;
    char pad04[4];
    float offset[3];
    unsigned char frequency[3];
    unsigned char phase[3];
    unsigned char x_amplitude;
    unsigned char z_amplitude;
} Entry;

extern void func_123C70(void *out);
extern void func_1255B0(float *out, float *a, float *b);
extern void func_017028(float *out, float fraction, float falloff);
extern void func_128CB0(float *out, float *in, float sx, float sy, float sz);
extern float fmodf(float x, float period);
extern float sinf(float x);

static __inline__ float angle_for_sample(unsigned char phase, unsigned char frequency,
                                         float rate, float time)
{
    const float pi = 3.1415927f;
    const float turn = 6.2831855f;
    float speed = ((float)frequency * 0.0011764707f + 0.7f) * ((rate * pi) / 180.0f);
    float angle = fmodf((float)phase * 0.024639944f - pi + speed * time, turn);

    if (angle < -pi)
        angle += turn;
    else if (pi <= angle)
        angle -= turn;
    return angle;
}

float func_175A68(Entry *entry, float *out)
{
    Obj *object = entry->object;
    Config *config = object->config;
    float offsets[3];
    float factor = 1.0f;
    float scale;

    func_123C70(out);
    if (config->mirrored != 0) {
        out[8] = -1.0f;
        out[0] = -1.0f;
    }

    if ((config->amplitude[0] != 0.0f || config->amplitude[1] != 0.0f
         || config->amplitude[2] != 0.0f)
        && (config->rotation[0] != 0.0f || config->rotation[1] != 0.0f
            || config->rotation[2] != 0.0f)) {
        float time = object->elapsed * 0.033333335f;
        float angle0 = angle_for_sample(entry->phase[0], entry->frequency[0], config->rotation[0], time);
        float angle1 = angle_for_sample(entry->phase[1], entry->frequency[1], config->rotation[1], time);
        float angle2 = angle_for_sample(entry->phase[2], entry->frequency[2], config->rotation[2], time);
        float x_amplitude = (float)entry->x_amplitude * 0.003921569f + 0.0f;
        float z_amplitude = (float)entry->z_amplitude * 0.003921569f + 0.0f;

        offsets[0] = sinf(angle0);
        offsets[1] = sinf(angle1);
        offsets[2] = sinf(angle2);
        offsets[0] *= x_amplitude;
        offsets[2] *= z_amplitude;
    } else {
        offsets[0] = 0.0f;
        offsets[1] = 0.0f;
        offsets[2] = 0.0f;
    }
    out[10] = entry->offset[1] + offsets[1];
    out[9] = entry->offset[0] + offsets[0];
    out[11] = offsets[2] + entry->offset[2];
    func_1255B0(out, out, object->transform);
    func_017028(&factor, entry->offset[2] / config->duration, config->falloff);
    scale = factor * config->scale * 0.000030517578f;
    func_128CB0(out, out, scale, scale, scale);
    return factor;
}
