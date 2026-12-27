/* RAC5 role
 * Symbol: func_103840
 * Name: InitEffectModuleData
 * Kind: descriptive
 * Subsystem: Effects / Start-up data
 * Confidence: high
 * Behavior: Start-up initializer of one effect module. When called with the
 *   default priority and the initialize flag it sets an identity rotation,
 *   computes three decay factors with expf, fills the tuning table of the
 *   module including one more decay factor, and fills an effect description
 *   with its sample table, bank and volume values.
 * Evidence: The two integer arguments and the 0xFFFF test are the usual
 *   start-up convention; the callee is expf with small negative arguments. The
 *   four floats at D_002ECEF8 are 0, 0, 0, 1. What each tuning value controls
 *   is not established, so the fields keep offset names.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x104A78
 */

/* LEVEL_15.REL:0x104A78 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct TuningPart {
    float f_044;
    float f_048;
    float f_04C;
    float f_050;
    float f_054;
    float f_058;
    float f_05C;
    float f_060;
    float f_064;
    float f_068;
    float f_06C;
    float f_070;
};

struct Tuning {
    float f_000;
    float f_004;
    unsigned int word_008;
    float f_00C;
    float f_010;
    float f_014;
    float f_018;
    float f_01C;
    float f_020;
    float f_024;
    float f_028;
    float f_02C;
    float f_030;
    float f_034;
    float f_038;
    float f_03C;
    float f_040;
    struct TuningPart part_044;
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
    float f_0BC;
    float f_0C0;
    float f_0C4;
    float f_0C8;
    float f_0CC;
    float f_0D0;
    float f_0D4;
    float f_0D8;
    float f_0DC;
    float f_0E0;
    float f_0E4;
    float f_0E8;
    float f_0EC;
    float f_0F0;
    float f_0F4;
    float f_0F8;
    float f_0FC;
    float f_100;
    float f_104;
    float f_108;
    float f_10C;
    float f_110;
    float f_114;
    float f_118;
    float f_11C;
    float f_120;
    float f_124;
    float f_128;
    float f_12C;
    float f_130;
    float f_134;
    float f_138;
    float f_13C;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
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

extern struct Vec4 D_002ECEF8;
extern float D_002ECF08;
extern float D_002ECF0C;
extern float D_002ECF10;
extern struct Tuning D_002ECF18;
extern struct EffectSettings D_002ED058;
extern const unsigned int D_0015DE08[];
extern const unsigned int D_00170E78;
extern float expf(float value);

static __inline__ void SetDecay(float *slow, float *slower, float *fast)
{
    *slow = expf(-(0.33333334f * STEP));
    *slower = expf(-(0.16666667f * STEP));
    *fast = expf(-(0.5f * STEP));
}

void func_103840(int enabled, int priority)
{
    if (priority != 0xFFFF || !enabled) {
        return;
    }
    D_002ECEF8.x = 0.0f;
    D_002ECEF8.y = 0.0f;
    D_002ECEF8.z = 0.0f;
    D_002ECEF8.w = 1.0f;
    SetDecay(&D_002ECF08, &D_002ECF0C, &D_002ECF10);
    D_002ECF18 = (struct Tuning){
        0.0f, 2e+1f, 7, 4e+1f, 1.8f, 2.12f, 0.08479999f, 0.5235988f, 1.5707964f,
        0.0f, (2.6666667f * STEP), 200.0f, 0.0f, 10.0f, (36.0f / STEP), 75.0f, 75.0f,
        {25.0f, 1e+1f, 0.0f, (1.3333334f * STEP), (0.04444445f * STEP * STEP), 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        (0.020943953f * STEP), (0.052359883f * STEP), 0.125f, 0.2f, (0.07853982f * 30.0f / 25.0f), (0.15707964f * 30.0f / 25.0f), 0.05f, 0.1f,
        (0.020943953f * STEP), (0.052359883f * STEP), 0.75f, 1.2f, (0.07853982f * 30.0f / 25.0f), (0.15707964f * 30.0f / 25.0f), 0.3f, 0.6f,
        (0.06666667f * STEP * STEP), 0.06f, expf(-0.06f), 1.0f, (0.16755162f * STEP), (0.25132746f * STEP), 0.015f,
        0.03f, (0.16755162f * STEP), (0.25132746f * STEP), 0.025f, 0.035f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.2f, 1.5f, 1.0f, 0.0f, -6.0f, 1.0f, 0.043633234f, 5.0f, 15.0f
    };
    D_002ED058 = (struct EffectSettings){
        f_04: 11.75f,
        f_08: 2.5833333f,
        f_0C: 5.9166665f,
        f_10: 0.7f,
        f_14: 1.0f,
        samples: D_0015DE08,
        bank: D_00170E78,
        f_20: 1.0f,
        f_24: 0.5f,
        f_28: 70.0f,
        f_2C: 250.0f
    };
}
