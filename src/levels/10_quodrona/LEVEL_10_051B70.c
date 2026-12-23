/* RAC5 role
 * Symbol: func_051B70
 * Name: SLIDE_StopSound
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Stops the looping sound of the slide when it plays, and clears
 *   the stored handle. The player argument is not read.
 * Evidence: func_081168 releases a positional sound, and D_00242148 is the
 *   state record of the slide. LEVEL_01:0x051A00, the ride along a path, calls
 *   it with the player. The same function in OpenRAC/rac-sac-decomp is named
 *   SLIDE_StopSound and takes the player record.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x051B70; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x051B70 */
typedef struct { char before[0x30]; int value; } State;
extern State D_00242148;
extern void func_081168(int);
void func_051B70(void *player)
{
    int value = D_00242148.value;
    if (value != 0) {
        func_081168(value);
        D_00242148.value = 0;
    }
}
