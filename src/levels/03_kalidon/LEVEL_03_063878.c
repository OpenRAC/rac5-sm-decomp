/* RAC5 role
 * Symbol: func_063878
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_080918 releases a positional sound. D_00253FD8 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x063878; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x063878 */
typedef struct { char before[0x38]; int value; } State;
extern State D_00253FD8;
extern void func_080918(int);
void func_063878(void *player)
{
    int value = D_00253FD8.value;
    if (value != 0) {
        func_080918(value);
        D_00253FD8.value = 0;
    }
}
