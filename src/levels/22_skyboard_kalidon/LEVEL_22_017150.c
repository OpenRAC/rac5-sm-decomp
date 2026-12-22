/* RAC5 role
 * Symbol: func_017150
 * Name: RunStateEntryAction
 * Kind: inferred
 * Subsystem: Game state / Transitions
 * Confidence: medium
 * Behavior: Reads a state number and runs the action of three of its values:
 *   state 1 stores 20 in a byte of the current display record, state 6 resets
 *   the audio object, and state 5 turns on the swirl effect when the level
 *   number is 5. All other states do nothing.
 * Evidence: func_0B8560 writes the byte +0x28 of a 0x6C-byte record and
 *   func_0A9CC0 pauses the sound channels and clears counters. The effect flag
 *   is the named import g_RENDEREFFECT_SWIRLY_Active. D_00177C70 is compared
 *   with level numbers in other functions; what the state numbers D_001817E8
 *   stand for is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x017150; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x017150 */
extern int D_001817E8;
extern int D_00177C70;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern void func_0B8560(unsigned char value);
extern void func_0A9CC0(void);

void func_017150(void)
{
    switch (D_001817E8) {
    case 1:
        func_0B8560(20);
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
        func_0A9CC0();
        break;
    case 5:
        if (D_00177C70 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    }
}
