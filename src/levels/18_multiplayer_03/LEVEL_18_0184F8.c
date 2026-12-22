/* RAC5 role
 * Symbol: func_0184F8
 * Name: RunStateEntryAction
 * Kind: inferred
 * Subsystem: Game state / Transitions
 * Confidence: medium
 * Behavior: Reads a state number and runs the action of three of its values:
 *   state 1 stores 20 in a byte of the current display record, state 6 resets
 *   the audio object, and state 5 turns on the swirl effect when the level
 *   number is 5. All other states do nothing.
 * Evidence: func_0B83B8 writes the byte +0x28 of a 0x6C-byte record and
 *   func_0A9858 pauses the sound channels and clears counters. The effect flag
 *   is the named import g_RENDEREFFECT_SWIRLY_Active. D_001D1A20 is compared
 *   with level numbers in other functions; what the state numbers D_001DEC68
 *   stand for is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0184F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0184F8 */
extern int D_001DEC68;
extern int D_001D1A20;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern void func_0B83B8(unsigned char value);
extern void func_0A9858(void);

void func_0184F8(void)
{
    switch (D_001DEC68) {
    case 1:
        func_0B83B8(20);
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
        func_0A9858();
        break;
    case 5:
        if (D_001D1A20 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    }
}
