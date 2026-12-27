/* RAC5 role
 * Symbol: func_0A3760
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0A35B8 uses D_001ABBB8 for visibility and calls D_00276860 between
 *   overlay elements. func_0A3940 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A43B0
 */
extern int D_001ABBB0[];
extern int D_001ABBB8[];
extern int D_00276860[];

#define FADE_TIMER D_001ABBB0
#define FADE_LEVEL D_001ABBB8
#define FADE_OUTPUT D_00276860

void func_0A3760(int index)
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
