/* RAC5 role
 * Symbol: func_150918
 * Name: InitMotionConstants
 * Kind: inferred
 * Subsystem: Core / Static initialisers
 * Confidence: medium
 * Behavior: Compiler-style static initialiser. When it is called for
 *   initialisation with the default priority it sets an identity quaternion,
 *   the sine and cosine of the angles 0.01, 0.03 and 0.1, and a parameter
 *   block of 21 words that holds decay rates, limits and a flag word. Any
 *   other call does nothing.
 * Evidence: The test for priority 0xFFFF together with a nonzero first
 *   argument is the usual form of a static initialiser, and LEVEL_23_140158
 *   has the same form for a similar block. No accepted reader of these values
 *   was found, so the purpose of the block is not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x151C40
 */

/* LEVEL_05.REL:0x151C40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float f0, f4, f8, fC;
    float f10, f14, f18, f1C;
    float f20, f24;
    int i28;
    float f2C;
    float f30, f34, f38, f3C;
    unsigned c40;
    int i44, i48, i4C, i50;
} Cfg;

extern Vec4 D_0037D9D8;
extern float D_0037D9E8[];
extern float D_0037D9EC[];
extern float D_0037D9F0[];
extern float D_0037D9F4[];
extern Cfg D_0037D9F8;
extern float D_0037DA4C[];
extern float D_0037DA50[];

extern void *memset(void *p, int c, unsigned n);
extern float powf(float x, float y);
extern float sinf(float x);
extern float cosf(float x);

void func_150918(void *a, int b)
{
    Cfg t;
    Cfg *d;

    if (b == 0xFFFF && a) {
        D_0037D9D8.x = 0.0f;
        D_0037D9D8.y = 0.0f;
        D_0037D9D8.z = 0.0f;
        D_0037D9D8.w = 1.0f;
        D_0037D9E8[0] = sinf((0.009999999776482582f * STEP));
        D_0037D9EC[0] = cosf((0.009999999776482582f * STEP));
        D_0037D9F0[0] = sinf(0.036f);
        D_0037D9F4[0] = cosf(0.036f);
        d = &D_0037D9F8;
        memset(&t, 0, sizeof(t));
        t.f0 = -(0.01666666753590107f * STEP * STEP);
        t.f4 = powf(0.6000000238418579f, STEP);
        t.f8 = 0.949999988079071f;
        t.fC = 0.5f;
        t.f10 = 0.5f;
        t.f14 = 0.6000000238418579f;
        t.f18 = 0.008f;
        t.f1C = 0.949999988079071f;
        t.f20 = 0.8500000238418579f;
        t.f24 = (4.5f / STEP);
        t.i28 = 2;
        t.f2C = 2.5f;
        t.f34 = 0.0425f;
        t.f38 = 5.0f;
        t.f3C = 100.0f;
        t.c40 = 0x868;
        *d = t;
        D_0037DA4C[0] = sinf(0.12f);
        D_0037DA50[0] = cosf(0.12f);
    }
}
