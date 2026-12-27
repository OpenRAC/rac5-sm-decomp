/* RAC5 role
 * Symbol: func_017320
 * Name: InitMultiplayerOptions
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Prepares shared level state and initializes the player options during
 *   startup.
 * Evidence: func_017078 calls this after parsing launch options. func_024118 and
 *   InitPlayerOptions receive separate regions of D_001E0428 and a zero argument.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x017348
 */
/* RAC5 role
 * Symbol: func_017378
 * Name: PostStartupMessage
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Posts message 5951 under key five for status one. All other values select
 *   message 5950 under key four.
 * Evidence: StartLevelModules registers this callback. Both calls to func_0C5B10 use 5707
 *   as the last argument.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0173A0
 */
extern void func_026658(void);
extern int func_026E70(void);
extern void func_024118(int a, int b);
extern void func_0242F8(int a, int b);
extern int func_0C5B10(int key, int state, int arg);
extern int D_001E0428;

void func_017320(void)
{
    func_026658();
    func_026E70();
    func_024118(D_001E0428 + 0x3C0, 0);
    func_0242F8(D_001E0428 + 0x14320, 0);
}

void func_017378(int a)
{
    switch (a) {
    case 1:
        func_0C5B10(5, 0x173F, 0x164B);
        break;
    case 0:
    default:
        func_0C5B10(4, 0x173E, 0x164B);
        break;
    }
}
