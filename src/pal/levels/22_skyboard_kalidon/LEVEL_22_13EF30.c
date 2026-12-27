/* RAC5 role
 * Symbol: func_13EF30
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets global defaults for a nonzero request with mode 0xFFFF.
 * Evidence: The record includes two decay factors scaled with powf for
 *   25 frames per second. The effect is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1401D8
 */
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

extern Head D_002E8660;
extern Record D_002E8670;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_13EF30(int object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_002E8670;
        D_002E8660.a = 0;
        D_002E8660.b = 0;
        D_002E8660.c = 0;
        D_002E8660.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0x22444444u;
        local.color1 = 0x88666666u;
        local.color2 = 0x00666666u;
        local.color3 = 0x00999999u;
        local.first = 6;
        local.second = 8;
        local.f18 = 0.012f;
        local.f1C = 0.024f;
        local.f20 = 0.05999999865889549f;
        local.f24 = 0.07000000029802322f;
        local.f28 = 0.09000000357627869f;
        local.f2C = 0.10999999940395355f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9900000095367432f, 30.0f * (1.0f / 25));
        local.f3C = powf(0.9950000047683716f, 30.0f * (1.0f / 25));
        *destination = local;
    }
}
