/* RAC5 role
 * Symbol: func_1B42C8
 * Name: InitParticleTuningRecord
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global header and fills a tuning record whose decay factors are for a step of
 *   1/25 s.
 * Evidence: The body calls powf(0.8, 30/25) and powf(0.85, 30/25). The effect that
 *   reads the record is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B5768
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Big {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    int w28;
    float f2C;
    float f30;
    float f34;
} Big;

typedef struct Small {
    int a;
    int b;
    int c;
    float d;
} Small;

extern Small D_003E7B58;
extern char D_003E7B68[];
extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);

void func_1B42C8(int a, int b)
{
    Big t;
    Big *dst;

    if (b == 0xFFFF && a != 0) {
        D_003E7B58.a = 0;
        D_003E7B58.b = 0;
        D_003E7B58.c = 0;
        D_003E7B58.d = 1.0f;
        dst = (Big *)D_003E7B68;
        memset(&t, 0, sizeof(Big));
        t.f00 = 0.1f;
        t.f04 = 0.2f;
        t.f08 = 0.2f;
        t.f0C = 0.3f;
        t.f10 = (10.00002f / STEP);
        t.f14 = 12.5f;
        t.f18 = (1.0f / 25);
        t.f1C = 0.12f;
        t.f20 = 0.0016f;
        t.f24 = (0.20943953f * STEP);
        t.w28 = 0x7F74A8F1;
        t.f2C = powf(0.8f, STEP);
        t.f30 = powf(0.85f, STEP);
        *dst = t;
    }
}
