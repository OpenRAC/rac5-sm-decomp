/* RAC5 role
 * Symbol: func_06A678
 * Name: EnterSteadyAim
 * Kind: descriptive
 * Subsystem: Shared / Third person aiming
 * Confidence: high
 * Behavior: When the entry blend reaches zero, switch to aim state 2, set the zoom
 *   factors to 1 and 0.8 and reset the blend with a step of -0.2. In steady aim skip the
 *   input helper for weapon 9.
 * Evidence: func_06B4A0 runs this before UpdateAimCameraBlend, which accepts stick
 *   rotation in state 2. The reason for the weapon exception is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x06A800
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad000[0x9A0];
    int state9A0;
    char pad9A4[0xE7C - 0x9A4];
    int modeE7C;
    char padE80[0xEFC - 0xE80];
    float fEFC;
    char padF00[0xF10 - 0xF00];
    long long bitsF10;
    char padF18[0xF44 - 0xF18];
    float fF44;
    float fF48;
    char padF4C[4];
    float fF50;
    char padF54[8];
    float fF5C;
    float fF60;
} Obj;

extern int func_04E070(Obj *o, int a, float b);
extern void func_08A3A8(int a);

void func_06A678(Obj *o)
{
    if (o->modeE7C != 2) {
        if (o->modeE7C < 3) {
            if (o->modeE7C == 1) {
                if (o->fF44 <= 0.0f) {
                    o->modeE7C = 2;
                    o->bitsF10 |= 2;
                    o->fF48 = -(0.16666667f * STEP);
                    o->fEFC = -0.5f;
                    o->fF44 = 1.0f;
                    o->fF50 = 1.0f;
                    o->fF5C = 1.0f;
                    o->fF60 = 0.8f;
                    func_04E070(o, 0, 0.0f);
                }
            }
        }
    } else {
        if (o->state9A0 != 9) {
            func_08A3A8(0);
        }
    }
}
