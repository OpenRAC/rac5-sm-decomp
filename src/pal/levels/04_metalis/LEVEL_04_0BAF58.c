/* RAC5 role
 * Symbol: func_0BAF58
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0BADB0 uses D_00215B78 for visibility and calls D_00342DA0 between
 *   overlay elements. func_0BB170 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BBC10
 */
extern int D_00215B70[];
extern int D_00215B78[];
extern int D_00342DA0[];

#define FADE_TIMER D_00215B70
#define FADE_LEVEL D_00215B78
#define FADE_OUTPUT D_00342DA0

void func_0BAF58(int index)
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
