/* RAC5 role
 * Symbol: func_061AF0
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_07D5B8 releases a positional sound. D_002208D8 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x061AF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x061AF0 */
typedef struct { char before[0x38]; int value; } State;
extern State D_002208D8;
extern void func_07D5B8(int);
void func_061AF0(void *player)
{
    int value = D_002208D8.value;
    if (value != 0) {
        func_07D5B8(value);
        D_002208D8.value = 0;
    }
}
