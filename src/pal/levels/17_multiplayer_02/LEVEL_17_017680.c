/* RAC5 role
 * Symbol: func_017680
 * Name: InitMultiplayerOptions
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Prepares shared level state and initializes the player options during
 *   startup.
 * Evidence: func_0173D8 calls this after parsing launch options. func_0244E8 and
 *   InitPlayerOptions receive separate regions of D_001D13A8 and a zero argument.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0176A8
 */
/* RAC5 role
 * Symbol: func_0176D8
 * Name: PostStartupMessage
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Posts message 5951 under key five for status one. All other values select
 *   message 5950 under key four.
 * Evidence: StartLevelModules registers this callback. Both calls to func_0C6078 use 5707
 *   as the last argument.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x017700
 */
extern void func_026A28(void);
extern int func_027240(void);
extern void func_0244E8(int a, int b);
extern void func_0246C8(int a, int b);
extern int func_0C6078(int key, int state, int arg);
extern int D_001D13A8;

void func_017680(void)
{
    func_026A28();
    func_027240();
    func_0244E8(D_001D13A8 + 0x3C0, 0);
    func_0246C8(D_001D13A8 + 0x14320, 0);
}

void func_0176D8(int a)
{
    switch (a) {
    case 1:
        func_0C6078(5, 0x173F, 0x164B);
        break;
    case 0:
    default:
        func_0C6078(4, 0x173E, 0x164B);
        break;
    }
}
