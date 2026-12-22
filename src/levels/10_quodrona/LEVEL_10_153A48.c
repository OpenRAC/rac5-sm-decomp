/* RAC5 role
 * Symbol: func_153A48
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
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x153A48; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x153A48 */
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

extern Vec4 D_0039AF18;
extern float D_0039AF28[];
extern float D_0039AF2C[];
extern float D_0039AF30[];
extern float D_0039AF34[];
extern Cfg D_0039AF38;
extern float D_0039AF8C[];
extern float D_0039AF90[];

extern void *memset(void *p, int c, unsigned n);
extern float powf(float x, float y);
extern float sinf(float x);
extern float cosf(float x);

void func_153A48(void *a, int b)
{
    Cfg t;
    Cfg *d;

    if (b == 0xFFFF && a) {
        D_0039AF18.x = 0.0f;
        D_0039AF18.y = 0.0f;
        D_0039AF18.z = 0.0f;
        D_0039AF18.w = 1.0f;
        D_0039AF28[0] = sinf(0.009999999776482582f);
        D_0039AF2C[0] = cosf(0.009999999776482582f);
        D_0039AF30[0] = sinf(0.030000001192092896f);
        D_0039AF34[0] = cosf(0.030000001192092896f);
        d = &D_0039AF38;
        memset(&t, 0, sizeof(t));
        t.f0 = -0.01666666753590107f;
        t.f4 = powf(0.6000000238418579f, 1.0f);
        t.f8 = 0.949999988079071f;
        t.fC = 0.5f;
        t.f10 = 0.5f;
        t.f14 = 0.6000000238418579f;
        t.f18 = 0.0066666672937572f;
        t.f1C = 0.949999988079071f;
        t.f20 = 0.8500000238418579f;
        t.f24 = 4.5f;
        t.i28 = 2;
        t.f2C = 3.0f;
        t.f34 = 0.050999999046325684f;
        t.f38 = 5.0f;
        t.f3C = 100.0f;
        t.c40 = 0x868;
        *d = t;
        D_0039AF8C[0] = sinf(0.10000000894069672f);
        D_0039AF90[0] = cosf(0.10000000894069672f);
    }
}
