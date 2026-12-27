/* RAC5 role
 * Symbol: func_1674D0
 * Name: RefreshTurretGunDisplay
 * Kind: inferred
 * Subsystem: Multiplayer / Player turret
 * Confidence: medium
 * Behavior: Sets the operator's display mode and forwards the current gun value with
 *   settings of 40, 100 and 75.
 * Evidence: func_1675A8 calls this when the owner key matches and flag 2 is set. Each
 *   indexed call uses the owner's player number minus one. The units are unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x168860
 */
void func_0A5C20(int a0, int a1, int a2);
void func_0A5B38(int a0, int a1);
void func_0A5B70(int a0, int a1);
void func_0A6178(void);
void func_0A5AF0(int a0, int a1);
void func_0A5A40(int a0, int a1);

void func_1674D0(char *a0)
{
    char *s0;

    s0 = *(char **)(a0 + 0x58);
    func_0A5C20(*(int *)(*(char **)s0 + 0xF4) - 1, 3, 2);
    func_0A5B38(*(int *)(*(char **)s0 + 0xF4) - 1, *(int *)(s0 + 0x28));
    func_0A5B70(*(int *)(*(char **)s0 + 0xF4) - 1, 0x28);
    func_0A6178();
    func_0A5AF0(*(int *)(*(char **)s0 + 0xF4) - 1, 0x64);
    func_0A5A40(*(int *)(*(char **)s0 + 0xF4) - 1, 0x4B);
}
