/* RAC5 role
 * Symbol: func_065BF8
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_082CA0 releases a positional sound. D_0024EA58 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x065BF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x065BF8 */
typedef struct { char before[0x38]; int value; } State;
extern State D_0024EA58;
extern void func_082CA0(int);
void func_065BF8(void *player)
{
    int value = D_0024EA58.value;
    if (value != 0) {
        func_082CA0(value);
        D_0024EA58.value = 0;
    }
}
