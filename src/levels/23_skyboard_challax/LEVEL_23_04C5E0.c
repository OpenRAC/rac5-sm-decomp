/* RAC5 role
 * Symbol: func_04C5E0
 * Name: SLIDE_StopSound
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Stops the looping sound of the slide when it plays, and clears
 *   the stored handle. The player argument is not read.
 * Evidence: func_077F38 releases a positional sound, and D_002061C8 is the
 *   state record of the slide. LEVEL_01:0x051A00, the ride along a path, calls
 *   it with the player. The same function in OpenRAC/rac-sac-decomp is named
 *   SLIDE_StopSound and takes the player record.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x04C5E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x04C5E0 */
typedef struct { char before[0x30]; int value; } State;
extern State D_002061C8;
extern void func_077F38(int);
void func_04C5E0(void *player)
{
    int value = D_002061C8.value;
    if (value != 0) {
        func_077F38(value);
        D_002061C8.value = 0;
    }
}
