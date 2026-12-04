/* USA LEVEL_01.REL:1C3938. Retained C reconstruction.
 * gnu-ee-trial-divpad-blockmove, gnu-ee-trial, -quiet -O2 -G0.
 * 1468 of 1468 bytes, 293 differing words. First byte at +0x26.
 * Reopen when another independent user of the presets establishes whether the
 * three addresses were named separately and how the copied block was typed.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned int color[4];
    int interval[2];
    float initial;
    float variation;
    float distance;
    float spread[4];
    float angular_step[2];
    float angle;
    float attenuation[2];
    unsigned char padding[4];
} EffectPreset;

extern Vec4 D_003985F0;
extern EffectPreset D_00398600[3];
extern void *memset(void *memory, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1C3938(int enabled, int index)
{
    EffectPreset preset;

    if (index != 0xffff || !enabled)
        return;

    D_003985F0.x = 0.0f;
    D_003985F0.w = 1.0f;
    D_003985F0.y = 0.0f;
    D_003985F0.z = 0.0f;

    memset(&preset, 0, sizeof(preset));
    preset.color[0] = 0xaa666666u;
    preset.color[1] = 0xbb888888u;
    preset.interval[0] = 15;
    preset.color[2] = 0x00ddddddu;
    preset.color[3] = 0x00ffffffu;
    preset.interval[1] = 30;
    preset.initial = 0.016666668f;
    preset.variation = 0.050000004f;
    preset.distance = 60.0f;
    preset.spread[0] = 0.02f;
    preset.spread[1] = 0.08f;
    preset.spread[2] = 0.15f;
    preset.spread[3] = 0.3f;
    preset.angular_step[0] = 0x1.aceea2p-5f;
    preset.angular_step[1] = 0x1.aceea2p-4f;
    preset.angle = 0.7853982f;
    preset.attenuation[0] = powf(0.99f, 1.0f);
    preset.attenuation[1] = powf(0.995f, 1.0f);
    preset.padding[1] = 2;
    D_00398600[0] = preset;

    memset(&preset, 0, sizeof(preset));
    preset.color[0] = 0xaa666666u;
    preset.color[1] = 0xbb888888u;
    preset.interval[0] = 15;
    preset.color[2] = 0x00ddddddu;
    preset.color[3] = 0x00ffffffu;
    preset.interval[1] = 30;
    preset.initial = 0.020000001f;
    preset.variation = 0.060000002f;
    preset.distance = 120.0f;
    preset.spread[0] = 0.02f;
    preset.spread[1] = 0.04f;
    preset.spread[2] = 0.08f;
    preset.spread[3] = 0.1f;
    preset.angular_step[0] = 0x1.aceea2p-5f;
    preset.angular_step[1] = 0x1.aceea2p-4f;
    preset.angle = 0.31415927f;
    preset.attenuation[0] = powf(0.97f, 1.0f);
    preset.attenuation[1] = powf(0.98f, 1.0f);
    preset.padding[1] = 2;
    D_00398600[1] = preset;

    memset(&preset, 0, sizeof(preset));
    preset.color[0] = 0xaa666666u;
    preset.color[1] = 0xbb888888u;
    preset.color[2] = 0x00ddddddu;
    preset.color[3] = 0x00ffffffu;
    preset.interval[0] = 15;
    preset.interval[1] = 30;
    preset.variation = 0.050000004f;
    preset.distance = 60.0f;
    preset.spread[1] = 0.05f;
    preset.spread[3] = 0.3f;
    preset.angular_step[0] = 0x1.aceea2p-5f;
    preset.angular_step[1] = 0x1.aceea2p-4f;
    preset.initial = 0.050000004f;
    preset.spread[0] = 0.05f;
    preset.spread[2] = 0.3f;
    preset.attenuation[0] = powf(0.1f, 1.0f);
    preset.attenuation[1] = powf(0.1f, 1.0f);
    preset.padding[1] = 2;
    D_00398600[2] = preset;
}
