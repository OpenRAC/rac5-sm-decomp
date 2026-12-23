/* RAC5 role
 * Symbol: func_06A718
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_088AA8 releases a positional sound. D_002883E8 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x06A718; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x06A718 */
typedef struct { char before[0x38]; int value; } State;
extern State D_002883E8;
extern void func_088AA8(int);
void func_06A718(void *player)
{
    int value = D_002883E8.value;
    if (value != 0) {
        func_088AA8(value);
        D_002883E8.value = 0;
    }
}
