/* RAC5 role
 * Symbol: func_158A88
 * Name: InitializeEffectParameters
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and loads default effect parameters.
 * Evidence: The guarded initialization stores timing values and weights
 *   computed by powf. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x159DB8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Tune {
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
    float f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    int i20;
    float f21, f22, f23, f24, f25;
    int i26, i27;
    int pad[3];
} Tune;

extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);
extern float D_0039CE30[4];
extern Tune D_0039CE40;

void func_158A88(int a, int b)
{
    if (b != 0xFFFF)
        return;
    if (a == 0)
        return;
    D_0039CE30[0] = 0.0f;
    D_0039CE30[1] = 0.0f;
    D_0039CE30[2] = 0.0f;
    D_0039CE30[3] = 1.0f;
    D_0039CE40 = (Tune){
        43.75f, 18.75f, (0.333333343f * STEP), (0.5f * STEP), 0.87f, (0.0523598827f * STEP), (0.418879062f * STEP), 50.0f,
        -(0.000222222254f * STEP * STEP), 10.0f, -(0.0222222246f * STEP * STEP), powf(0.6f, 30.0f * (1.0f / 25)), 0.8f, 0.7f, 0.5f, 0.6f,
        (0.00666666729f * STEP), 0.99f, 0.95f, (4.5f / STEP), 2, 2.5f, 0.0f, (0.051f / STEP), 10.0f, 30.0f,
        0xB69, 0x200
    };
}
