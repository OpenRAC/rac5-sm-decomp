/* RAC5 role
 * Symbol: func_1CA448
 * Name: InitOrientedEffectTuning
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, sets a
 *   global orientation to identity and fills a tuning record of rates, times and two
 *   colors for a step of 1/25 s.
 * Evidence: The body stores 0, 0, 0, 1 in D_003ADD30 and calls powf(0.97, 30/25). The
 *   effect that reads the record is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1CB950
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void *memset(void *s, int c, unsigned int n);
extern float powf(float x, float y);

typedef struct Cfg {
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
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    int c40;
    int c44;
    int c48;
    int c4C;
} Cfg;

extern float D_003ADD30[4];
extern Cfg D_003ADD40;

void func_1CA448(void *p, int id)
{
    Cfg c;
    Cfg *dst;

    if (id == 0xFFFF && p != 0) {
        D_003ADD30[0] = 0.0f;
        D_003ADD30[1] = 0.0f;
        D_003ADD30[2] = 0.0f;
        D_003ADD30[3] = 1.0f;
        dst = &D_003ADD40;
        memset(&c, 0, sizeof(c));
        c.f00 = (0.016666668f * STEP * STEP);
        c.f04 = powf(0.97f, STEP);
        c.f08 = 0.3f;
        c.f0C = 0.12f;
        c.f10 = 0.24f;
        c.f14 = 0.1f;
        c.f18 = 0.3f;
        c.f1C = 0.75f;
        c.f20 = 1.0f;
        c.f24 = (0.104719765f * STEP);
        c.f28 = (0.20943953f * STEP);
        c.f34 = 12.5f;
        c.f38 = 18.75f;
        c.f3C = 0.3f;
        c.c40 = 0xFF74A8F1;
        c.c44 = 0xFF7694BE;
        c.c48 = 1;
        c.c4C = 2;
        *dst = c;
    }
}
