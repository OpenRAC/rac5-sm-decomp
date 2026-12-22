/* RAC5 role
 * Symbol: func_016C68
 * Name: RunStateEntryAction
 * Kind: inferred
 * Subsystem: Game state / Transitions
 * Confidence: medium
 * Behavior: Reads a state number and runs the action of three of its values:
 *   state 1 stores 20 in a byte of the current display record, state 6 resets
 *   the audio object, and state 5 turns on the swirl effect when the level
 *   number is 5. All other states do nothing.
 * Evidence: func_0A3910 writes the byte +0x28 of a 0x6C-byte record and
 *   func_094DB0 pauses the sound channels and clears counters. The effect flag
 *   is the named import g_RENDEREFFECT_SWIRLY_Active. D_00131510 is compared
 *   with level numbers in other functions; what the state numbers D_00136268
 *   stand for is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x016C68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x016C68 */
extern int D_00136268;
extern int D_00131510;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern void func_0A3910(unsigned char value);
extern void func_094DB0(void);

void func_016C68(void)
{
    switch (D_00136268) {
    case 1:
        func_0A3910(20);
        break;
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 6:
        func_094DB0();
        break;
    case 5:
        if (D_00131510 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    }
}
