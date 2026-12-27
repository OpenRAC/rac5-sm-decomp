/* RAC5 role
 * Symbol: func_095E08
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_095C60 uses D_00151338 for visibility and calls D_0023FDE0 between
 *   overlay elements. func_095F08 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x096A10
 */
extern int D_00151330[];
extern int D_00151338[];
extern int D_0023FDE0[];

#define FADE_TIMER D_00151330
#define FADE_LEVEL D_00151338
#define FADE_OUTPUT D_0023FDE0

void func_095E08(int index)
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
