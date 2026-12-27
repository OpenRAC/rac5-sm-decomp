/* RAC5 role
 * Symbol: func_0462A0
 * Name: ClampPlayerMotion
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Adds the supplied change to the player's motion value and limits it to a
 *   minimum of -0.72.
 * Evidence: UpdatePlayerState and UpdatePlayerOnTrack both apply this adjustment. Only
 *   the lower bound is enforced. The motion axis is uncertain.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x046398
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

void func_0462A0(void *a0, float a1)
{
    float f0 = *(float *)((char *)a0 + 0x1B8);
    float f1 = -(0.6f * STEP);

    f0 = f0 + a1;
    *(float *)((char *)a0 + 0x1B8) = f0;
    if (f0 < f1) {
        *(float *)((char *)a0 + 0x1B8) = f1;
    }
}
