/* RAC5 role
 * Symbol: func_05AAF8
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_073510 releases a positional sound. D_0018AD58 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x05AAF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x05AAF8 */
typedef struct { char before[0x38]; int value; } State;
extern State D_0018AD58;
extern void func_073510(int);
void func_05AAF8(void *player)
{
    int value = D_0018AD58.value;
    if (value != 0) {
        func_073510(value);
        D_0018AD58.value = 0;
    }
}
