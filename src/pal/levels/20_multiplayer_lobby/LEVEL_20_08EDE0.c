/* RAC5 role
 * Symbol: func_08EDE0
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_08EC38 uses D_0010CE18 for visibility and calls D_00199D20 between
 *   overlay elements. func_08EFC0 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08F9C0
 */
extern int D_0010CE10[];
extern int D_0010CE18[];
extern int D_00199D20[];

#define FADE_TIMER D_0010CE10
#define FADE_LEVEL D_0010CE18
#define FADE_OUTPUT D_00199D20

void func_08EDE0(int index)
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
