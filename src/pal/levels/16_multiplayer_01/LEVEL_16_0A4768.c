/* RAC5 role
 * Symbol: func_0A4768
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0A45C0 uses D_001AA738 for visibility and calls D_002764E0 between
 *   overlay elements. func_0A4948 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A53B8
 */
extern int D_001AA730[];
extern int D_001AA738[];
extern int D_002764E0[];

#define FADE_TIMER D_001AA730
#define FADE_LEVEL D_001AA738
#define FADE_OUTPUT D_002764E0

void func_0A4768(int index)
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
