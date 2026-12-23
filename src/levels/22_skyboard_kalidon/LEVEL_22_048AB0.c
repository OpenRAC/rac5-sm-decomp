/* RAC5 role
 * Symbol: func_048AB0
 * Name: SLIDE_StopSound
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Stops the looping sound of the slide when it plays, and clears
 *   the stored handle. The player argument is not read.
 * Evidence: func_073510 releases a positional sound, and D_0018A948 is the
 *   state record of the slide. LEVEL_01:0x051A00, the ride along a path, calls
 *   it with the player. The same function in OpenRAC/rac-sac-decomp is named
 *   SLIDE_StopSound and takes the player record.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x048AB0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x048AB0 */
typedef struct { char before[0x30]; int value; } State;
extern State D_0018A948;
extern void func_073510(int);
void func_048AB0(void *player)
{
    int value = D_0018A948.value;
    if (value != 0) {
        func_073510(value);
        D_0018A948.value = 0;
    }
}
