/* RAC5 role
 * Symbol: func_0585D0
 * Name: SLIDE_StopSound
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Stops the looping sound of the slide when it plays, and clears
 *   the stored handle. The player argument is not read.
 * Evidence: func_088AA8 releases a positional sound, and D_00287FD8 is the
 *   state record of the slide. LEVEL_01:0x051A00, the ride along a path, calls
 *   it with the player. The same function in OpenRAC/rac-sac-decomp is named
 *   SLIDE_StopSound and takes the player record.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0585D0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0585D0 */
typedef struct { char before[0x30]; int value; } State;
extern State D_00287FD8;
extern void func_088AA8(int);
void func_0585D0(void *player)
{
    int value = D_00287FD8.value;
    if (value != 0) {
        func_088AA8(value);
        D_00287FD8.value = 0;
    }
}
