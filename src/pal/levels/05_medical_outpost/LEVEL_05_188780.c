/* RAC5 role
 * Symbol: func_188780
 * Name: InitializeTuningTables
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Installs default coefficients in two records and resets their header.
 * Evidence: The assignments to D_0038E2B8 and D_0038E2E0 include three decay factors.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x189BD8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float powf(float x, float y);

typedef struct {
    float a;
    float b;
    float pad[4];
    float c;
    float d;
    void *ptr;
} TuneA;

typedef struct {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    char z[0];
} TuneB;

typedef struct {
    int w0;
    int w4;
    int w8;
    float wC;
} Head;

extern Head D_0038E2A0;
extern float D_0038E2B0;
extern TuneA D_0038E2B8;
extern TuneB D_0038E2E0;
extern char D_001F77B8[];

void func_188780(int a, int id)
{
    if (id == 0xFFFF) {
        if (a) {
            D_0038E2A0.w0 = 0;
            D_0038E2A0.w4 = 0;
            D_0038E2A0.w8 = 0;
            D_0038E2A0.wC = 1.0f;
            D_0038E2B0 = 36.0f;
            D_0038E2B8 = (TuneA){ a: powf(0.95f, 30.0f * (1.0f / 25)), b: powf(0.95f, 30.0f * (1.0f / 25)), c: (0.030000001192092896f * STEP), d: (0.05000000447034836f * STEP), ptr: D_001F77B8 };
            D_0038E2E0 = (TuneB){ (0.004444445017725229f * (STEP * STEP)), powf(0.35f, 30.0f * (1.0f / 25)), 2.4f, 1.4f, 2.0f, 3.6f, 2.5f };
        }
    }
}
