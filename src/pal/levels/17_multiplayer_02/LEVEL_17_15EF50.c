/* RAC5 role
 * Symbol: func_15EF50
 * Name: RefreshTurretGunDisplay
 * Kind: inferred
 * Subsystem: Multiplayer / Player turret
 * Confidence: medium
 * Behavior: Sets the operator's display mode and forwards the current gun value with
 *   settings of 40, 100 and 75.
 * Evidence: func_15F028 calls this when the owner key matches and flag 2 is set. Each
 *   indexed call uses the owner's player number minus one. The units are unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1602F0
 */
void func_0A5888(int a0, int a1, int a2);
void func_0A57A0(int a0, int a1);
void func_0A57D8(int a0, int a1);
void func_0A5DE0(void);
void func_0A5758(int a0, int a1);
void func_0A56A8(int a0, int a1);

void func_15EF50(char *a0)
{
    char *s0;

    s0 = *(char **)(a0 + 0x58);
    func_0A5888(*(int *)(*(char **)s0 + 0xF4) - 1, 3, 2);
    func_0A57A0(*(int *)(*(char **)s0 + 0xF4) - 1, *(int *)(s0 + 0x28));
    func_0A57D8(*(int *)(*(char **)s0 + 0xF4) - 1, 0x28);
    func_0A5DE0();
    func_0A5758(*(int *)(*(char **)s0 + 0xF4) - 1, 0x64);
    func_0A56A8(*(int *)(*(char **)s0 + 0xF4) - 1, 0x4B);
}
