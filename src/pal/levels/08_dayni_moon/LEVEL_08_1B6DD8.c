/* RAC5 role
 * Symbol: func_1B6DD8
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_003E7FA8 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B8290
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int a;
    int b;
    int c;
    float d;
} R;
typedef struct {
    float f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24;
    int i28;
    float f2C, f30;
    unsigned char c34;
} P;
extern R D_003E7FA8;
extern P D_003E7FB8;
extern float powf(float x, float y);
extern void *memset(void *s, int c, unsigned n);

void func_1B6DD8(int a, int b)
{
    P p;
    P *dst;

    if (b == 0xFFFF && a != 0) {
        D_003E7FA8.a = 0;
        D_003E7FA8.b = 0;
        D_003E7FA8.c = 0;
        D_003E7FA8.d = 1.0f;
        memset(&p, 0, sizeof(P));
        dst = &D_003E7FB8;
        p.f0 = 0.4f;
        p.f4 = 0.6f;
        p.f8 = 0.8f;
        p.fC = 1.2f;
        p.f10 = 25.0f;
        p.f14 = 31.25f;
        p.f18 = 0.24f;
        p.f1C = (0.3f * STEP);
        p.f20 = (0.0133333355f * STEP * STEP);
        p.f24 = (0.104719765f * STEP);
        p.i28 = 0x7F7F7F7F;
        p.f2C = powf(0.85f, 30.0f * (1.0f / 25.0f));
        p.f30 = powf(0.87f, 30.0f * (1.0f / 25.0f));
        p.c34 = 1;
        *dst = p;
    }
}
