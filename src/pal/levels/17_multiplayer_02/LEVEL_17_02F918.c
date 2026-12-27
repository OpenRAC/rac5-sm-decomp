/* RAC5 role
 * Symbol: func_02F918
 * Name: InitColoredParticleTuning
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global header and fills a tuning record of four colors, two lifetimes of 12 and
 *   20 frames and the rates for a step of 1/25 s.
 * Evidence: The body stores the four colors first and calls powf for a decay factor.
 *   The effect that reads the record is not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x02F9F8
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
    float f40;
    float f44;
    unsigned char pad48;
    unsigned char tag49;
    unsigned char pad4A[2];
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_001D32C8;
extern Record D_001D32D8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_02F918(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_001D32D8;
        D_001D32C8.a = 0;
        D_001D32C8.b = 0;
        D_001D32C8.c = 0;
        D_001D32C8.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0x80353231u;
        local.color1 = 0x808A817Cu;
        local.color2 = 0x00353231u;
        local.color3 = 0x008A817Cu;
        local.first = 12;
        local.second = 20;
        local.f18 = 0.06f;
        local.f1C = (0.0833333358168602f * STEP);
        local.f24 = 0.05000000074505806f;
        local.f28 = 0.125f;
        local.f2C = 0.15000000596046448f;
        local.f30 = 0.30000001192092896f;
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = (0.20943953096866608f * STEP);
        local.f3C = 1.5707963705062866f;
        local.f40 = powf(0.9900000095367432f, STEP);
        local.f44 = powf(0.9950000047683716f, STEP);
        local.tag49 = 0x24;
        *destination = local;
    }
}
