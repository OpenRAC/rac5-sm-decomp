/* RAC5 role
 * Symbol: func_044548
 * Name: SLIDE_StopSound
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Stops the looping sound of the slide when it plays, and clears
 *   the stored handle. The player argument is not read.
 * Evidence: func_0655E8 releases a positional sound, and D_00180E78 is the
 *   state record of the slide. LEVEL_01:0x051A00, the ride along a path, calls
 *   it with the player. The same function in OpenRAC/rac-sac-decomp is named
 *   SLIDE_StopSound and takes the player record.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x044548, LEVEL_21.REL + 0x044548; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x044548 */
typedef struct { char before[0x30]; int value; } State;
extern State D_00180E78;
extern void func_0655E8(int);
void func_044548(void *player)
{
    int value = D_00180E78.value;
    if (value != 0) {
        func_0655E8(value);
        D_00180E78.value = 0;
    }
}
