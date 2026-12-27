/* RAC5 role
 * Symbol: func_166978
 * Name: InitTuningGlobals
 * Kind: descriptive
 * Subsystem: Static initialization / Effect tuning
 * Confidence: high
 * Behavior: Runs only when the first argument is not zero and the second is
 *   0xFFFF. It sets the vector D_002D6B30 to (0, 0, 0, 1), the factor
 *   D_002D6B40 to 0.975 raised to about 1.2 and two 0x50-byte tuning records. The records
 *   D_002D6B48 and D_002D6B98 share their times, angles of plus and minus 7.2
 *   degrees and colors and differ in one value pair (0.05 and 0.15 against
 *   0.03 and 0.1) and in two counts (10 and 15 against 4 and 8).
 * Evidence: The guard on 0xFFFF with a flag is the usual static
 *   initialization entry of a source file. The record fields are known only by
 *   offset and value, so the field names for steps, angles and counts are
 *   inferred and the owner of the tables is not established.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x167D48
 */

/* LEVEL_17.REL:0x167D48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Tuning {
    float step;
    float damping;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float minAngle;
    float maxAngle;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    unsigned int colorA;
    unsigned int colorB;
    int minCount;
    int maxCount;
} Tuning;

extern Vec4 D_002D6B30;
extern float D_002D6B40;
extern Tuning D_002D6B48;
extern Tuning D_002D6B98;

extern float powf(float x, float y);
extern void *memset(void *out, int value, unsigned int size);

static __inline__ void SetWideTuning(Tuning *out)
{
    Tuning t;

    memset(&t, 0, sizeof(t));
    t.step = (0.011111112f * STEP * STEP);
    t.damping = powf(0.97f, STEP);
    t.f08 = 0.3f;
    t.f0C = 0.16f;
    t.f10 = 0.32f;
    t.f14 = 0.05f;
    t.f18 = 0.15f;
    t.f1C = 0.05f;
    t.f20 = 0.15f;
    t.minAngle = -(0.104719765f * STEP);
    t.maxAngle = (0.104719765f * STEP);
    t.f34 = 25.0f;
    t.f38 = 37.5f;
    t.f3C = 0.5f;
    t.colorA = 0xFF2F4AC7;
    t.colorB = 0xFF4064CF;
    t.minCount = 10;
    t.maxCount = 15;
    *out = t;
}

static __inline__ void SetNarrowTuning(Tuning *out)
{
    Tuning t;

    memset(&t, 0, sizeof(t));
    t.step = (0.011111112f * STEP * STEP);
    t.damping = powf(0.97f, STEP);
    t.f08 = 0.3f;
    t.f0C = 0.16f;
    t.f10 = 0.32f;
    t.f14 = 0.03f;
    t.f18 = 0.1f;
    t.f1C = 0.03f;
    t.f20 = 0.1f;
    t.minAngle = -(0.104719765f * STEP);
    t.maxAngle = (0.104719765f * STEP);
    t.f34 = 25.0f;
    t.f38 = 37.5f;
    t.f3C = 0.5f;
    t.colorA = 0xFF2F4AC7;
    t.colorB = 0xFF4064CF;
    t.minCount = 4;
    t.maxCount = 8;
    *out = t;
}


void func_166978(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        float *damping = &D_002D6B40;
        D_002D6B30.x = 0.0f;
        D_002D6B30.y = 0.0f;
        D_002D6B30.z = 0.0f;
        D_002D6B30.w = 1.0f;
        *damping = powf(0.975f, STEP);
        SetWideTuning(&D_002D6B48);
        SetNarrowTuning(&D_002D6B98);
    }
}
