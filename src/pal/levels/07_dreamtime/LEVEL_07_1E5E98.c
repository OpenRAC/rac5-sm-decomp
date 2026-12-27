/* RAC5 role
 * Symbol: func_1E5E98
 * Name: InitializeTuning1D76E0
 * Kind: inferred
 * Subsystem: Level state
 * Confidence: medium
 * Behavior: Resets the shared block and fills a parameter record with timed
 *   values and decay factors.
 * Evidence: The mode check for 0xFFFF guards the record copy and two powf
 *   calls. The field meanings are inferred.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1E73A8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned int color0;
    unsigned int color1;
    unsigned int color2;
    unsigned int color3;
    int first;
    int second;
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
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003AE608;
extern Record D_003AE618;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1E5E98(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003AE618;
        D_003AE608.a = 0;
        D_003AE608.b = 0;
        D_003AE608.c = 0;
        D_003AE608.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0x22009154u;
        local.color1 = 0x8811D7BAu;
        local.color2 = 0x00009154u;
        local.color3 = 0x0011D7BAu;
        local.first = 4;
        local.second = 8;
        local.f18 = 0.012f;
        local.f1C = 0.024f;
        local.f20 = 0.05000000074505806f;
        local.f24 = 0.15000000596046448f;
        local.f28 = 0.25f;
        local.f2C = 0.30000001192092896f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9900000095367432f, (30.0f * (1.0f / 25)));
        local.f3C = powf(0.9950000047683716f, (30.0f * (1.0f / 25)));
        *destination = local;
    }
}
