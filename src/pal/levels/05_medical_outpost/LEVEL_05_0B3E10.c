/* RAC5 role
 * Symbol: func_0B3E10
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0B3C68 uses D_001EBA38 for visibility and calls D_00314460 between
 *   overlay elements. func_0B3F10 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B4AB8
 */
extern int D_001EBA30[];
extern int D_001EBA38[];
extern int D_00314460[];

#define FADE_TIMER D_001EBA30
#define FADE_LEVEL D_001EBA38
#define FADE_OUTPUT D_00314460

void func_0B3E10(int index)
{
    int level;
    int value;
    int *out;
    int *slot;

    if (FADE_TIMER[index] != 0) {
        FADE_TIMER[index] = FADE_TIMER[index] - 1;
    }
    level = FADE_TIMER[index];
    out = &FADE_LEVEL[index];
    if (level == 0) {
        *out = *out - 6;
    } else {
        *out = *out + 6;
    }
    {
        int max = 0xff;
        if (FADE_LEVEL[index] > max) {
            FADE_LEVEL[index] = max;
        }
    }
    if (FADE_LEVEL[index] < 0) {
        FADE_LEVEL[index] = 0;
    }
    slot = &FADE_OUTPUT[index];
    value = 0;
    if (FADE_TIMER[index] != 0) {
        value = *slot;
    }
    *slot = value;
}
