/* RAC5 role
 * Symbol: func_056D30
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_0737C8 releases a positional sound. D_001EB9A8 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x056D30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x056D30 */
typedef struct { char before[0x38]; int value; } State;
extern State D_001EB9A8;
extern void func_0737C8(int);
void func_056D30(void *player)
{
    int value = D_001EB9A8.value;
    if (value != 0) {
        func_0737C8(value);
        D_001EB9A8.value = 0;
    }
}
