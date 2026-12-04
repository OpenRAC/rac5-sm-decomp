/* USA LEVEL_15.REL and LEVEL_21.REL at 0x10CE10.
 * Linked with pinned, 1308 of 1320 bytes.
 * 317 differing words by offset, first difference at +0x0.
 * Recover the nested tuning record and the lifetimes of the two powf inputs,
 * then compare the load and store schedule.
 */
struct Tuning {
    float *table;
    unsigned int word_004;
    float f_008;
    float f_00C;
    float f_010;
    float f_014;
    float f_018;
    unsigned int word_01C;
    unsigned int word_020;
    float f_024;
    float f_028;
    float f_02C;
    float f_030;
    float f_034;
    float f_038;
    float f_03C;
    float power_040;
    float f_044;
    float f_048;
    unsigned int word_04C;
    unsigned int word_050;
    unsigned int word_054;
    unsigned int word_058;
    char pad_05C[0x68];
    float f_0C4;
    char pad_0C8[0x4];
    float f_0CC;
    float f_0D0;
    float f_0D4;
    unsigned int word_0D8;
    unsigned int word_0DC;
    float f_0E0;
    float f_0E4;
    float f_0E8;
    float f_0EC;
    float f_0F0;
    float f_0F4;
    float f_0F8;
    float power_0FC;
    float f_100;
    float f_104;
    unsigned int word_108;
    unsigned int word_10C;
    unsigned int word_110;
    unsigned int word_114;
    char pad_118[0x68];
    unsigned int word_180;
    unsigned int word_184;
    float f_188;
    float f_18C;
    float f_190;
    float f_194;
    unsigned int word_198;
    unsigned int word_19C;
    float f_1A0;
    float f_1A4;
    float f_1A8;
    float f_1AC;
    float f_1B0;
    float f_1B4;
    float f_1B8;
    float f_1BC;
    unsigned int word_1C0;
    float f_1C4;
    float f_1C8;
    unsigned int word_1CC;
    unsigned int word_1D0;
    float f_1D4;
    float f_1D8;
    unsigned int word_1DC;
    unsigned int word_1E0;
    float f_1E4;
    float f_1E8;
    char pad_1EC[0x14];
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

extern struct Defaults D_002EF6C0;
extern char D_002EF6E0[];
extern char D_002EF8E0[];
extern float D_0016FF20[];
extern const unsigned int D_0015DE08[];
extern unsigned int D_00170E78;
extern float expf(float value);
extern float powf(float value, float exponent);
extern void *memset(void *dest, int value, unsigned int size);

void func_10CE10(int enabled, int slot)
{
    struct Tuning tuning;
    struct EffectSettings *effect;
    float power;

    if (slot != 0xFFFF || !enabled)
        return;

    D_002EF6C0.origin[0] = 0.0f;
    D_002EF6C0.origin[3] = 1.0f;
    D_002EF6C0.origin[1] = 0.0f;
    D_002EF6C0.origin[2] = 0.0f;
    D_002EF6C0.decay[0] = expf(-0.5f);
    D_002EF6C0.decay[1] = expf(-0.26666668f);
    D_002EF6C0.decay[2] = expf(-0.5f);

    memset(&tuning, 0, sizeof(tuning));
    tuning.table = D_0016FF20;
    tuning.word_004 = 4;
    tuning.f_008 = 0.75000006f;
    tuning.f_00C = 0.2f;
    tuning.f_018 = 0.97f;
    tuning.word_020 = 0xB5U;
    tuning.f_024 = 2.5f;
    tuning.f_028 = 3.5f;
    tuning.f_02C = 18.0f;
    tuning.f_034 = 0.177f;
    tuning.f_038 = 0.19100001f;
    tuning.f_03C = -0.01f;
    tuning.f_030 = 2e+1f;
    tuning.f_010 = 0.3f;
    tuning.f_014 = 0.95f;
    tuning.word_01C = 0x87FF1041U;
    power = powf(1.0f, 1.0f);
    tuning.f_044 = 6.0f;
    tuning.f_048 = 12.0f;
    tuning.word_04C = 0xFFFF0000U;
    tuning.word_050 = 0xFFFF7000U;
    tuning.word_058 = 2;
    tuning.f_0C4 = 1.5000001f;
    tuning.f_0CC = 0.1f;
    tuning.f_0D0 = 0.85f;
    tuning.word_0DC = 0xA9U;
    tuning.f_0E0 = 0.9f;
    tuning.f_0E4 = 1.3f;
    tuning.f_0E8 = 3e+1f;
    tuning.f_0EC = 45.0f;
    tuning.f_0F0 = 0.28f;
    tuning.f_0F8 = 0.045f;
    tuning.word_054 = 2;
    tuning.power_040 = power;
    tuning.f_0D4 = 0.95f;
    tuning.word_0D8 = 0x87FF1041U;
    tuning.f_0F4 = 0.3f;
    tuning.power_0FC = powf(0.99f, 1.0f);
    tuning.f_104 = 4.0f;
    tuning.word_10C = 0xFFFF8040U;
    tuning.word_114 = 1;
    tuning.word_180 = 0xB4U;
    tuning.f_188 = 0.75f;
    tuning.f_18C = 8.0f;
    tuning.f_190 = -0.050000004f;
    tuning.word_198 = 6;
    tuning.word_19C = 0x19;
    tuning.f_1A0 = 0.3926991f;
    tuning.f_1A4 = 1.5707964f;
    tuning.f_1AC = 1e+1f;
    tuning.f_1B0 = 31.415926f;
    tuning.f_1B4 = 5.0f;
    tuning.word_1C0 = 0xFFFFFFFFU;
    tuning.f_1C4 = 0.005f;
    tuning.f_1C8 = 0.02f;
    tuning.word_1CC = 0x74U;
    tuning.word_1DC = 0xBAU;
    tuning.word_1E0 = 0x87FF0041U;
    tuning.f_1E4 = 2.0f;
    tuning.f_100 = 2.0f;
    tuning.word_108 = 0xFFFFFFFFU;
    tuning.word_110 = 1;
    tuning.word_184 = 0x87FF0041U;
    tuning.f_194 = 5.0f;
    tuning.f_1A8 = 5.0f;
    tuning.f_1B8 = 2.0f;
    tuning.f_1BC = 1.0f;
    tuning.word_1D0 = 0x87FF0041U;
    tuning.f_1D4 = 2.0f;
    tuning.f_1D8 = 1.0f;
    tuning.f_1E8 = 1.0f;
    *(struct Tuning *)D_002EF6E0 = tuning;

    effect = (struct EffectSettings *)D_002EF8E0;
    memset(effect, 0, sizeof(*effect));
    effect->f_04 = 9.1f;
    effect->f_2C = 200.0f;
    effect->f_08 = 2.1f;
    effect->f_0C = 6.1f;
    effect->f_10 = 0.9f;
    effect->f_14 = 1.1f;
    effect->samples = D_0015DE08;
    effect->bank = D_00170E78;
    effect->f_20 = 1.0f;
    effect->f_24 = 0.5f;
    effect->f_28 = 50.0f;
}
