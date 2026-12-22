/* RAC5 role
 * Symbol: func_1E7080
 * Name: TriggerArmedTimer
 * Kind: inferred
 * Subsystem: Objects / Timed state
 * Confidence: medium
 * Behavior: Handles a message for an armed timer record. Returns 0 when the
 *   elapsed time is negative or the record is not armed. Otherwise it sets the
 *   timer to 1, marks the record as running, stops the old sound, starts the
 *   sound D_003AFF58 at the actor and returns 1. The message, its three values
 *   and the owner are not read.
 * Evidence: The state is the byte at 0x28, the timer the float at 0x24 and
 *   the sound handle the pointer at 0x20. func_083F98 stops a positional sound
 *   and func_083E30 starts one with four floats of the sound record. The
 *   callers pass all five unread arguments.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E7080; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E7080 */
extern void func_083F98(char *record);
extern void func_083E30(unsigned char *a0, unsigned char *a1, int i2, int i3, int i4, int i5, int i6, int i7, float f0, float f1, float f2, float f3);
extern unsigned char *D_003AFF58;

int func_1E7080(unsigned char *o, unsigned char *a1, float x, int message, int value1, int value2, int value3, void *owner)
{
    unsigned char *g;

    if (x < 0.0f) {
        return 0;
    }
    if (o[0x28] == 1) {
        *(float *)(o + 0x24) = 1.0f;
        o[0x28] = 2;
        if (*(char **)(o + 0x20) != 0) {
            func_083F98(*(char **)(o + 0x20));
            *(char **)(o + 0x20) = 0;
        }
        g = D_003AFF58;
        if (g != 0) {
            func_083E30(a1, g, 0, 0, 0, 0, 0, 1, *(float *)(g + 0x14), *(float *)(g + 0x18), *(float *)(g + 0x1C), *(float *)(g + 0x20));
        }
        return 1;
    }
    return 0;
}
