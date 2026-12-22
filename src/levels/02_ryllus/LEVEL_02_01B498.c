/* RAC5 role
 * Symbol: func_01B498
 * Name: RunStateEntryAction
 * Kind: inferred
 * Subsystem: Game state / Transitions
 * Confidence: medium
 * Behavior: Reads a state number and runs the action of three of its values:
 *   state 1 stores 20 in a byte of the current display record, state 6 resets
 *   the audio object, and state 5 turns on the swirl effect when the level
 *   number is 5. All other states do nothing.
 * Evidence: func_0D0928 writes the byte +0x28 of a 0x6C-byte record and
 *   func_0C2128 pauses the sound channels and clears counters. The effect flag
 *   is the named import g_RENDEREFFECT_SWIRLY_Active. D_0022F770 is compared
 *   with level numbers in other functions; what the state numbers D_002470E8
 *   stand for is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x01B498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x01B498 */
extern int D_002470E8;
extern int D_0022F770;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern void func_0D0928(unsigned char value);
extern void func_0C2128(void);

void func_01B498(void)
{
    switch (D_002470E8) {
    case 1:
        func_0D0928(20);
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
        func_0C2128();
        break;
    case 5:
        if (D_0022F770 == 5) {
            g_RENDEREFFECT_SWIRLY_Active = 1;
        }
        break;
    }
}
