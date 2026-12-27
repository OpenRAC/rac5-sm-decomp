/* RAC5 role
 * Symbol: func_1A0A70
 * Name: ResetTuningPair
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Resets the heading record and initializes two sets of tuning
 *   values.
 * Evidence: Two Tune assignments follow the sentinel test. The use of each
 *   coefficient is uncertain.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1A1EF8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float powf(float x, float y);

typedef struct {
    int w0;
    int w4;
    int w8;
    float wC;
} Head;

typedef struct {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    char z[0];
} Tune;

extern Head D_003AC7A8;
extern Tune D_003AC7B8;
extern Tune D_003AC7D8;

void func_1A0A70(int a, int id)
{
    if (id == 0xFFFF) {
        if (a) {
            D_003AC7A8.w0 = 0;
            D_003AC7A8.w4 = 0;
            D_003AC7A8.w8 = 0;
            D_003AC7A8.wC = 1.0f;
            D_003AC7B8 = (Tune){ (0.10000000894069672f * STEP), powf(0.0f, 30.0f * (1.0f / 25.0f)), 0.5f, 0.5f, 0.10000000149011612f, 0.5f, 0.5f };
            D_003AC7D8 = (Tune){ 0.36f, powf(0.0f, 30.0f * (1.0f / 25.0f)), 0.10000000149011612f, 0.10000000149011612f, 0.0f, 0.5f, 0.5f };
        }
    }
}
