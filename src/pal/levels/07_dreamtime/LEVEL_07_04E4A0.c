/* RAC5 role
 * Symbol: func_04E4A0
 * Name: InitializeEffectTables
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Fills static effect tables with colors, rates and timing ranges.
 * Evidence: The records include packed colors and weights calculated by
 *   powf. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x04E5E8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float expf(float x);
extern float powf(float x, float y);

typedef struct { float f[15]; float g; int tail[0]; } TblA;
typedef struct { float f[16]; unsigned i[4]; int tail[0]; } TblB;
typedef struct { float f[14]; unsigned i[4]; int tail[0]; } TblD;
typedef struct { int z0, z4, z8; float one; } TblV;

extern TblV D_0024A8F8;
extern TblA D_0024A908;
extern float D_0024A948;
extern float D_0024A94C;
extern TblB D_0024A950;
extern TblB D_0024A9A0;
extern TblD D_0024A9F0;

void func_04E4A0(int a, int b)
{
    if (b == 0xFFFF && a != 0) {
        float *p48 = &D_0024A948;
        float *p4c = &D_0024A94C;

        D_0024A8F8.z0 = 0;
        D_0024A8F8.z4 = 0;
        D_0024A8F8.z8 = 0;
        D_0024A8F8.one = 1.0f;
        {
            D_0024A908 = (TblA){
                { -(0.2f * STEP), (0.33333334f * STEP), (0.33333334f * STEP), expf(-(0.33333334f * STEP)),
                  -(0.022222225f * STEP * STEP), (0.022222225f * STEP * STEP), (0.33333334f * STEP), expf(-(0.33333334f * STEP)),
                  -(0.33333334f * STEP), (0.33333334f * STEP), (0.33333334f * STEP), expf(-(0.33333334f * STEP)),
                  -(0.011111112f * STEP * STEP), (0.33333334f * STEP), (0.33333334f * STEP) },
                expf(-(0.33333334f * STEP))
            };
        }
        *p48 = expf(-(0.5f * STEP));
        *p4c = expf(-(0.33333334f * STEP));
        {
            D_0024A950 = (TblB){
                { [0] = 0.00288000004f, [1] = powf(1.0f, 30.0f * (1.0f / 25)), [2] = 0.2f, [3] = (0.01f * STEP),
                  [4] = (0.02f * STEP), [5] = 0.1f, [6] = 0.25f, [7] = 0.3f, [8] = 0.4f,
                  [13] = 8.25f, [14] = 12.5f, [15] = 1.0f },
                { 0xFFFFFFFF, 0xFFFFBBBB, 1, 2 }
            };
        }
        {
            D_0024A9A0 = (TblB){
                { [1] = powf(0.97f, 30.0f * (1.0f / 25)), [2] = 0.1f, [3] = (0.01f * STEP), [4] = (0.02f * STEP),
                  [5] = 0.25f, [6] = 0.3f, [7] = 0.5f, [8] = 0.6f, [10] = 0.0599999987f,
                  [13] = 4.25f, [14] = 8.5f, [15] = 1.0f },
                { 0xFFFFFFFF, 0x80FFFFFF, 9, 9 }
            };
        }
        {
            D_0024A9F0 = (TblD){
                { [0] = powf(0.97f, 30.0f * (1.0f / 25)), [4] = 0.15f, [5] = 0.15f, [6] = 0.6f,
                  [7] = 1.0f, [9] = 6.2831855f, [10] = -(0.01f * STEP), [11] = (0.01f * STEP),
                  [12] = 50.0f, [13] = 75.0f },
                { 0x60FFFFFF, 0x80FFFFFF, 9, 9 }
            };
        }
    }
}
