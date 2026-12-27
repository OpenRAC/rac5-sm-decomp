/* RAC5 role
 * Symbol: func_005C68
 * Name: StepSpringAngles
 * Kind: inferred
 * Subsystem: Motion
 * Confidence: medium
 * Behavior: Integrates angular motion using the frame interval and wraps
 *   three angles.
 * Evidence: The calculation uses a scaled acceleration and full rotations.
 *   The controlled object is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x005C98
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned long u64;
typedef struct {
    unsigned char pad00[0x40];
    u64 flags;
    unsigned char pad48[0xA0 - 0x48];
    float a0;
    unsigned char padA4[0xB0 - 0xA4];
    int mode;
    unsigned char padB4[0x14C - 0xB4];
    float a1;
    unsigned char pad150[0x26C - 0x150];
    float cur;
    unsigned char pad270[4];
    float target;
    unsigned char pad278[4];
    float gain;
    unsigned char pad280[0x354 - 0x280];
    float a2;
} State;
extern State *D_0014E5D4[1];
extern float func_002120(float a, float b, float c, float d, float e);

void func_005C68(void)
{
    State *s = D_0014E5D4[0];
    if (s->mode != 2) {
        s->cur = 0.0f;
        return;
    }
    if (s->target != 0.0f) {
        s->flags |= 0x10ULL;
        D_0014E5D4[0]->flags |= 0x20ULL;
    }
    D_0014E5D4[0]->cur = func_002120(D_0014E5D4[0]->cur, D_0014E5D4[0]->target, (0.055850543f * STEP * STEP),
                                  D_0014E5D4[0]->gain * -2.617994f * (1.0f / 25),
                                  D_0014E5D4[0]->gain * 2.617994f * (1.0f / 25));
    if (__builtin_fabsf(D_0014E5D4[0]->cur) < 0.00048828125f)
        return;
    if ((unsigned char)(D_0014E5D4[0]->flags >> 19) & 1) {
        float a = D_0014E5D4[0]->a1 + D_0014E5D4[0]->cur;
        if (a > 3.14159265f)
            a -= 6.28318531f;
        else if (a < -3.14159265f)
            a += 6.28318531f;
        D_0014E5D4[0]->a1 = a;
    }
    {
        float b = D_0014E5D4[0]->a0 + D_0014E5D4[0]->cur;
        if (b > 3.14159265f)
            b -= 6.28318531f;
        else if (b < -3.14159265f)
            b += 6.28318531f;
        D_0014E5D4[0]->a0 = b;
    }
    {
        float c = D_0014E5D4[0]->a2 + D_0014E5D4[0]->cur;
        if (c > 3.14159265f)
            c -= 6.28318531f;
        else if (c < -3.14159265f)
            c += 6.28318531f;
        D_0014E5D4[0]->a2 = c;
    }
}
