/* RAC5 role
 * Symbol: func_0B5868
 * Name: FadePlayerOverlay
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Count down one player's timer and adjust opacity by six within the byte
 *   range. Clear the drawing callback as soon as the timer expires, even while the
 *   overlay fades out.
 * Evidence: func_0B56C0 uses D_001FC6B8 for visibility and calls D_003285A0 between
 *   overlay elements. func_0B5968 clears the same three entries.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B6520
 */
extern int D_001FC6B0[];
extern int D_001FC6B8[];
extern int D_003285A0[];

#define FADE_TIMER D_001FC6B0
#define FADE_LEVEL D_001FC6B8
#define FADE_OUTPUT D_003285A0

void func_0B5868(int index)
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
