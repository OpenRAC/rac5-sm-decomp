/* RAC5 role
 * Symbol: func_0563D8
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_072D30 releases a positional sound. D_001EBBA8 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0563D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0563D8 */
typedef struct { char before[0x38]; int value; } State;
extern State D_001EBBA8;
extern void func_072D30(int);
void func_0563D8(void *player)
{
    int value = D_001EBBA8.value;
    if (value != 0) {
        func_072D30(value);
        D_001EBBA8.value = 0;
    }
}
