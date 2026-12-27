/* RAC5 role
 * Symbol: func_18C8A0
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets global defaults for a nonzero request with priority 0xFFFF.
 *   Scales decay for 25 frames per second.
 * Evidence: The initializer uses powf and writes D_003A0028. The effect name
 *   and some field meanings are unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18DD18
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct G {
    int f0;
    int f4;
    int f8;
    float fC;
} G;

typedef struct Params {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    int f28;
    float f2C;
    float f30;
    float f34;
} Params;

extern G D_003A0018;
extern Params D_003A0028;
extern void *memset(void *p, int c, unsigned n);
extern float powf(float x, float y);

void func_18C8A0(int a, int b)
{
    Params p;
    Params *d;

    if (b == 0xFFFF && a != 0) {
        D_003A0018.f0 = 0;
        D_003A0018.f4 = 0;
        D_003A0018.f8 = 0;
        D_003A0018.fC = 1.0f;
        d = &D_003A0028;
        memset(&p, 0, sizeof(p));
        p.f0 = 0.30000001192092896f;
        p.f4 = 0.4000000059604645f;
        p.f8 = 0.6000000238418579f;
        p.fC = 0.800000011920929f;
        p.f10 = 37.5f;
        p.f14 = 50.0f;
        p.f18 = 0.12f;
        p.f1C = (0.15000000596046448f * STEP);
        p.f20 = (0.0016666669398546219f * STEP * STEP);
        p.f24 = (0.10471976548433304f * STEP);
        p.f28 = 0x7F7F7F7F;
        p.f2C = powf(0.8500000238418579f, 30.0f * (1.0f / 25));
        p.f30 = powf(0.8700000047683716f, 30.0f * (1.0f / 25));
        *d = p;
    }
}
