/* RAC5 role
 * Symbol: func_0B2B18
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0B2970 uses D_001E64B8 for visibility and calls D_0030FD20 between
 *   overlay elements. func_0B2C18 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B37D0
 */
extern int D_001E64B0[];
extern int D_001E64B8[];
extern int D_0030FD20[];

#define FADE_TIMER D_001E64B0
#define FADE_LEVEL D_001E64B8
#define FADE_OUTPUT D_0030FD20

void func_0B2B18(int index)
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
