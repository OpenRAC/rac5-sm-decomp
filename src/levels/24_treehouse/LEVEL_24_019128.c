/* RAC5 role
 * Symbol: func_019128
 * Name: RunStateEntryAction
 * Kind: inferred
 * Subsystem: Game state / Transitions
 * Confidence: medium
 * Behavior: Reads a state number and runs the action of three of its values:
 *   state 1 stores 20 in a byte of the current display record, state 6 resets
 *   the audio object, and state 5 turns on the swirl effect when the level
 *   number is 5. All other states do nothing.
 * Evidence: func_0C38E0 writes the byte +0x28 of a 0x6C-byte record and
 *   func_0B50D8 pauses the sound channels and clears counters. The effect flag
 *   is the named import g_RENDEREFFECT_SWIRLY_Active. D_001EB570 is compared
 *   with level numbers in other functions; what the state numbers D_001FBAE8
 *   stand for is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x019128; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x019128 */
extern int D_001FBAE8;
extern int D_001EB570;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern void func_0C38E0(unsigned char value);
extern void func_0B50D8(void);

void func_019128(void)
{
    switch (D_001FBAE8) {
    case 1:
        func_0C38E0(20);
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
        func_0B50D8();
        break;
    case 5:
        if (D_001EB570 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    }
}
