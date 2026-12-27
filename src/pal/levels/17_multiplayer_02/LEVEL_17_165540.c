/* RAC5 role
 * Symbol: func_165540
 * Name: InitRotationStep
 * Kind: descriptive
 * Subsystem: Math / Rotation
 * Confidence: high
 * Behavior: Sets the origin vector and builds a 3.6 degree rotation about the Y axis for
 *   a non-null object in mode 0xFFFF.
 * Evidence: D_002D6AC8 receives opposite sine terms in the XZ plane and a unit Y
 *   diagonal. D_002D6AB8 ends in one.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x166908
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_002D6AB8;
extern Record D_002D6AC8;
extern void *memset(void *dst, int value, unsigned int size);
extern float cosf(float value);
extern float sinf(float value);

void func_165540(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_002D6AC8;
        D_002D6AB8.a = 0;
        D_002D6AB8.b = 0;
        D_002D6AB8.c = 0;
        D_002D6AB8.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = cosf((0.05235988274216652f * STEP));
        local.f08 = -sinf((0.05235988274216652f * STEP));
        local.f10 = 1.0f;
        local.f18 = sinf((0.05235988274216652f * STEP));
        local.f20 = cosf((0.05235988274216652f * STEP));
        *destination = local;
    }
}
