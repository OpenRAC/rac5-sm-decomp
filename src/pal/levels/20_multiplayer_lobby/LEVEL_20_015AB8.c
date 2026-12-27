/* RAC5 role
 * Symbol: func_015AB8
 * Name: InitMultiplayerOptions
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Prepares shared level state and initializes the player options during
 *   startup.
 * Evidence: func_015810 calls this after parsing launch options. func_0216E0 and
 *   InitPlayerOptions receive separate regions of D_00137A28 and a zero argument.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x015AE0
 */
/* RAC5 role
 * Symbol: func_015B10
 * Name: PostStartupMessage
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Posts message 5951 under key five for status one. All other values select
 *   message 5950 under key four.
 * Evidence: StartLevelModules registers this callback. Both calls to func_0B1068 use 5707
 *   as the last argument.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x015B38
 */
extern void func_023BB0(void);
extern int func_0243C8(void);
extern void func_0216E0(int a, int b);
extern void func_0218C0(int a, int b);
extern int func_0B1068(int key, int state, int arg);
extern int D_00137A28;

void func_015AB8(void)
{
    func_023BB0();
    func_0243C8();
    func_0216E0(D_00137A28 + 0x3C0, 0);
    func_0218C0(D_00137A28 + 0x14320, 0);
}

void func_015B10(int a)
{
    switch (a) {
    case 1:
        func_0B1068(5, 0x173F, 0x164B);
        break;
    case 0:
    default:
        func_0B1068(4, 0x173E, 0x164B);
        break;
    }
}
