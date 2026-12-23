/* RAC5 role
 * Symbol: func_056180
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_0655E8 releases a positional sound. D_00181288 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x056180, LEVEL_21.REL + 0x056180; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x056180 */
typedef struct { char before[0x38]; int value; } State;
extern State D_00181288;
extern void func_0655E8(int);
void func_056180(void *player)
{
    int value = D_00181288.value;
    if (value != 0) {
        func_0655E8(value);
        D_00181288.value = 0;
    }
}
