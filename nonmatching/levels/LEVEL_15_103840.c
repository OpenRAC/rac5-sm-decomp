/* USA LEVEL_15.REL and LEVEL_21.REL at 0x103840.
 * Linked with pinned, 1260 of 1208 bytes.
 * 282 differing words by offset, first difference at +0x0.
 * Trace the consumers of the tuning record to recover its nested groups and
 * original constant lifetimes before retrying.
 */
struct Tuning {
    char pad_000[0x4];
    float f_004;
    unsigned int word_008;
    float f_00C;
    float f_010;
    float f_014;
    float f_018;
    float f_01C;
    float f_020;
    char pad_024[0x4];
    float f_028;
    float f_02C;
    char pad_030[0x4];
    float f_034;
    float f_038;
    float f_03C;
    float f_040;
    float f_044;
    float f_048;
    char pad_04C[0x4];
    float f_050;
    float f_054;
    float f_058;
    char pad_05C[0x18];
    float f_074;
    float f_078;
    float f_07C;
    float f_080;
    float f_084;
    float f_088;
    float f_08C;
    float f_090;
    float f_094;
    float f_098;
    float f_09C;
    float f_0A0;
    float f_0A4;
    float f_0A8;
    float f_0AC;
    float f_0B0;
    float f_0B4;
    float f_0B8;
    float decay_0BC;
    float f_0C0;
    float f_0C4;
    float f_0C8;
    float f_0CC;
    float f_0D0;
    float f_0D4;
    float f_0D8;
    float f_0DC;
    float f_0E0;
    char pad_0E4[0x24];
    float f_108;
    float f_10C;
    float f_110;
    char pad_114[0x4];
    float f_118;
    float f_11C;
    float f_120;
    float f_124;
    float f_128;
    char pad_12C[0x14];
};

struct Defaults {
    float origin[4];
    float decay[3];
};

struct EffectSettings {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    const unsigned int *samples;
    unsigned int bank;
    float f_20;
    float f_24;
    float f_28;
    float f_2C;
};

extern struct Defaults D_002ECEF8;
extern char D_002ECF18[];
extern char D_002ED058[];
extern const unsigned int D_0015DE08[];
extern unsigned int D_00170E78;
extern float expf(float value);
extern void *memset(void *dest, int value, unsigned int size);

void func_103840(int enabled, int slot)
{
    struct Tuning tuning;
    struct EffectSettings *effect;

    if (slot != 0xFFFF || !enabled)
        return;

    D_002ECEF8.origin[0] = 0.0f;
    D_002ECEF8.origin[3] = 1.0f;
    D_002ECEF8.origin[1] = 0.0f;
    D_002ECEF8.origin[2] = 0.0f;
    D_002ECEF8.decay[0] = expf(-0.33333334f);
    D_002ECEF8.decay[1] = expf(-0.16666667f);
    D_002ECEF8.decay[2] = expf(-0.5f);

    memset(&tuning, 0, sizeof(tuning));
    tuning.f_004 = 2e+1f;
    tuning.f_00C = 4e+1f;
    tuning.f_010 = 1.5000001f;
    tuning.f_014 = 1.7666668f;
    tuning.f_018 = 0.058888894f;
    tuning.f_01C = 0.5235988f;
    tuning.f_020 = 1.5707964f;
    tuning.f_028 = 2.6666667f;
    tuning.f_02C = 2.4e+2f;
    tuning.f_034 = 12.0f;
    tuning.f_038 = 36.0f;
    tuning.f_040 = 9e+1f;
    tuning.f_03C = 9e+1f;
    tuning.f_044 = 25.0f;
    tuning.word_008 = 7;
    tuning.f_048 = 1e+1f;
    tuning.f_050 = 1.3333334f;
    tuning.f_054 = 0.04444445f;
    tuning.f_058 = 3.0f;
    tuning.f_07C = 0.125f;
    tuning.f_08C = 0.05f;
    tuning.f_090 = 0.1f;
    tuning.f_094 = 0.020943953f;
    tuning.f_098 = 0.052359883f;
    tuning.f_09C = 0.75f;
    tuning.f_0A0 = 1.2f;
    tuning.f_0A4 = 0.07853982f;
    tuning.f_074 = 0.020943953f;
    tuning.f_078 = 0.052359883f;
    tuning.f_084 = 0.07853982f;
    tuning.f_080 = 0.2f;
    tuning.f_088 = 0.15707964f;
    tuning.f_0A8 = 0.15707964f;
    tuning.f_0AC = 0.3f;
    tuning.f_0B0 = 0.6f;
    tuning.f_0B4 = 0.06666667f;
    tuning.f_0B8 = 0.050000004f;
    tuning.decay_0BC = expf(-0.050000004f);
    tuning.f_0CC = 0.015f;
    tuning.f_0D0 = 0.03f;
    tuning.f_0D4 = 0.16755162f;
    tuning.f_0D8 = 0.25132746f;
    tuning.f_0DC = 0.025f;
    tuning.f_0E0 = 0.035f;
    tuning.f_108 = 0.2f;
    tuning.f_10C = 1.5f;
    tuning.f_118 = -5.0000005f;
    tuning.f_11C = 1.0f;
    tuning.f_120 = 0.043633234f;
    tuning.f_124 = 5.0f;
    tuning.f_128 = 15.0f;
    tuning.f_0C0 = 1.0f;
    tuning.f_0C4 = 0.16755162f;
    tuning.f_0C8 = 0.25132746f;
    tuning.f_110 = 1.0f;
    *(struct Tuning *)D_002ECF18 = tuning;

    effect = (struct EffectSettings *)D_002ED058;
    memset(effect, 0, sizeof(*effect));
    effect->f_04 = 14.1f;
    effect->f_2C = 250.0f;
    effect->f_08 = 3.1f;
    effect->f_0C = 7.1f;
    effect->f_10 = 0.7f;
    effect->samples = D_0015DE08;
    effect->bank = D_00170E78;
    effect->f_20 = 1.0f;
    effect->f_24 = 0.5f;
    effect->f_28 = 70.0f;
    effect->f_14 = 1.0f;
}
