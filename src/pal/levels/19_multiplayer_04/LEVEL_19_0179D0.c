/* RAC5 role
 * Symbol: func_0179D0
 * Name: InitMultiplayerOptions
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Prepares shared level state and initializes the player options during
 *   startup.
 * Evidence: func_017A28 calls this after parsing launch options. func_024710 and
 *   InitPlayerOptions receive separate regions of D_001E0228 and a zero argument.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0179F8
 */
/* RAC5 role
 * Symbol: func_017A28
 * Name: PostStartupMessage
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Posts message 5951 under key five for status one. All other values select
 *   message 5950 under key four.
 * Evidence: StartLevelModules registers this callback. Both calls to func_0C6410 use 5707
 *   as the last argument.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x017A50
 */
extern void func_026C50(void);
extern int func_027468(void);
extern void func_024710(int a, int b);
extern void func_0248F0(int a, int b);
extern int func_0C6410(int key, int state, int arg);
extern int D_001E0228;

void func_0179D0(void)
{
    func_026C50();
    func_027468();
    func_024710(D_001E0228 + 0x3C0, 0);
    func_0248F0(D_001E0228 + 0x14320, 0);
}

void func_017A28(int a)
{
    switch (a) {
    case 1:
        func_0C6410(5, 0x173F, 0x164B);
        break;
    case 0:
    default:
        func_0C6410(4, 0x173E, 0x164B);
        break;
    }
}
