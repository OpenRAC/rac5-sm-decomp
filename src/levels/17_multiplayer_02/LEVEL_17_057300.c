/* RAC5 role
 * Symbol: func_057300
 * Name: StopModeSound
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Stops the looping sound of one movement mode of the player when
 *   it plays, and clears the stored handle. The player argument is not read.
 * Evidence: func_073DB0 releases a positional sound. D_001DCB28 is the
 *   request record of the mode whose per-frame function is LEVEL_01:0x0640A0;
 *   that function and LEVEL_01:0x063F50 pass the player. The name of the mode
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x057300; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x057300 */
typedef struct { char before[0x38]; int value; } State;
extern State D_001DCB28;
extern void func_073DB0(int);
void func_057300(void *player)
{
    int value = D_001DCB28.value;
    if (value != 0) {
        func_073DB0(value);
        D_001DCB28.value = 0;
    }
}
