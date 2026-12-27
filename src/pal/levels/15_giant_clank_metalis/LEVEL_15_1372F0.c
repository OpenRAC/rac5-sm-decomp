/* RAC5 role
 * Symbol: func_1372F0
 * Name: SetTransitionFactor
 * Kind: descriptive
 * Subsystem: Giant Clank / Scene update
 * Confidence: medium
 * Behavior: Sets the shared scene factor to 3.75.
 * Evidence: func_0F5360 calls this in both the message and fade states. The value is 4.5
 *   divided by the frame rate adjustment. Its units are unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x1389E8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f;
} S;

extern S D_002F50C0;

void func_1372F0(void)
{
    D_002F50C0.f = (4.5f / STEP);
}
