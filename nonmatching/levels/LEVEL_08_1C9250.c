/* USA LEVEL_08.REL 0x1C9250.
 * Profile pinned linked 1144/1160 bytes.
 * 286 differing words, starting at +0x0.
 * Next trial. Compare the allocation of the local effect record against the
 * actual pairing of retail load/store sites. Recover the FPR save order
 * separately.
 */

typedef struct {
    unsigned int color[4];
    int count[2];
    float scale[10];
} EffectSettings;

extern float D_003E89E8[4];
extern EffectSettings D_003E89F8;
extern EffectSettings D_003E8A38;
extern EffectSettings D_003E8A78;
extern void *memset(void *out, int value, unsigned int bytes);
extern float powf(float base, float exponent);

void func_1C9250(int enable, int selector)
{
    EffectSettings settings;
    float exponent = 1.0f;
    float scale_a = 0.05235988274216652f;
    float scale_b = 0.10471976548433304f;
    float sample_a = 0.99f;
    float sample_b = 0.995f;

    if (selector == 0xFFFF && enable) {
        D_003E89E8[0] = 0.0f;
        D_003E89E8[3] = 1.0f;
        D_003E89E8[1] = 0.0f;
        D_003E89E8[2] = 0.0f;

        memset(&settings, 0, sizeof(settings));
        settings.color[1] = 0xB080A0A0;
        settings.count[1] = 22;
        settings.color[0] = 0xB08080A0;
        settings.color[2] = 0x008080A0;
        settings.color[3] = 0x0080A0A0;
        settings.count[0] = 15;
        settings.scale[1] = 0.083333333f;
        settings.scale[4] = 0.2f;
        settings.scale[0] = 0.050000004f;
        settings.scale[2] = 0.1f;
        settings.scale[3] = 0.15f;
        settings.scale[5] = 0.3f;
        settings.scale[6] = scale_a;
        settings.scale[7] = scale_b;
        settings.scale[8] = powf(sample_a, exponent);
        settings.scale[9] = powf(sample_b, exponent);
        D_003E89F8 = settings;

        memset(&settings, 0, sizeof(settings));
        settings.color[1] = 0xFFFFFFFF;
        settings.color[0] = 0xFFFFFFFF;
        settings.count[0] = 7;
        settings.count[1] = 11;
        settings.scale[0] = 0.100000009f;
        settings.scale[1] = 0.166666667f;
        settings.color[2] = 0x00FFFFFF;
        settings.color[3] = 0x00FFFFFF;
        settings.scale[2] = 0.1f;
        settings.scale[4] = 0.3f;
        settings.scale[5] = 0.4f;
        settings.scale[3] = 0.15f;
        settings.scale[6] = scale_a;
        settings.scale[7] = scale_b;
        settings.scale[8] = powf(sample_a, exponent);
        settings.scale[9] = powf(sample_b, exponent);
        D_003E8A38 = settings;

        memset(&settings, 0, sizeof(settings));
        settings.color[0] = 0xAA666666;
        settings.color[1] = 0xBB888888;
        settings.color[2] = 0x00DDDDDD;
        settings.count[0] = 30;
        settings.color[3] = 0x00FFFFFF;
        settings.count[1] = 45;
        settings.scale[1] = 0.066666667f;
        settings.scale[2] = 0.1f;
        settings.scale[4] = 0.3f;
        settings.scale[5] = 0.4f;
        settings.scale[0] = 0.050000004f;
        settings.scale[3] = 0.15f;
        settings.scale[6] = scale_a;
        settings.scale[7] = scale_b;
        settings.scale[8] = powf(sample_a, exponent);
        settings.scale[9] = powf(sample_b, exponent);
        D_003E8A78 = settings;
    }
}
