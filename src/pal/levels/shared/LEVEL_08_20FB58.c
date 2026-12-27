/* RAC5 role
 * Symbol: func_20FB58
 * Name: AdvanceLoopTimer
 * Kind: descriptive
 * Subsystem: Animation / Playback
 * Confidence: high
 * Behavior: Adds 1/25 second to elapsed time and wraps at the configured period.
 * Evidence: The comparison includes equality. Only one period is subtracted, even if the
 *   result still exceeds it.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x2110C8
 */
typedef struct {
    char pad[0x14];
    float f14;
    char pad2[0x4];
    float f1C;
} S;

void func_20FB58(S *a0)
{
    float t = a0->f14 + (1.0f / 25.0f);

    a0->f14 = t;
    if (a0->f1C <= t) {
        a0->f14 = t - a0->f1C;
    }
}
