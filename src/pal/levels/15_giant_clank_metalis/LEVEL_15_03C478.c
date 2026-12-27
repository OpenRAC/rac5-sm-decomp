/* RAC5 role
 * Symbol: func_04A490
 * Name: ApplyPlayerGravity
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Add the supplied change to vertical speed and limit downward speed to 0.456
 *   per frame.
 * Evidence: UpdateLedgeGrabSubstates passes the sum of two gravity terms and clears the
 *   same field on contact. The lower bound is -0.38 times 30/25.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x03C530
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad[0x1B8];
    float v;
} T;

void func_04A490(T *a0, float k)
{
    float v = a0->v + k;
    a0->v = v;
    if (v < -(0.38f * STEP)) {
        a0->v = -(0.38f * STEP);
    }
}
