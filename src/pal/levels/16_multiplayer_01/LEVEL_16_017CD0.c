/* RAC5 role
 * Symbol: func_017CD0
 * Name: InitMultiplayerOptions
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Prepares shared level state and initializes the player options during
 *   startup.
 * Evidence: func_017A28 calls this after parsing launch options. func_024B68 and
 *   InitPlayerOptions receive separate regions of D_001E00A8 and a zero argument.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x017CF8
 */
/* RAC5 role
 * Symbol: func_017D28
 * Name: PostStartupMessage
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Posts message 5951 under key five for status one. All other values select
 *   message 5950 under key four.
 * Evidence: StartLevelModules registers this callback. Both calls to func_0C6B38 use 5707
 *   as the last argument.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x017D50
 */
extern void func_0270A8(void);
extern int func_0278C0(void);
extern void func_024B68(int a, int b);
extern void func_024D48(int a, int b);
extern int func_0C6B38(int key, int state, int arg);
extern int D_001E00A8;

void func_017CD0(void)
{
    func_0270A8();
    func_0278C0();
    func_024B68(D_001E00A8 + 0x3C0, 0);
    func_024D48(D_001E00A8 + 0x14320, 0);
}

void func_017D28(int a)
{
    switch (a) {
    case 1:
        func_0C6B38(5, 0x173F, 0x164B);
        break;
    case 0:
    default:
        func_0C6B38(4, 0x173E, 0x164B);
        break;
    }
}
