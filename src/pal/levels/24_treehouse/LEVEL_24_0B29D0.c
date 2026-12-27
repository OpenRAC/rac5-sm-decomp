/* RAC5 role
 * Symbol: func_0B29D0
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B29B0 the first byte of the 256-byte buffer is zero and
 *   D_001CD658 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B3628
 */
extern unsigned char D_001CD658[];
extern unsigned char D_001CD430[];
extern unsigned char D_001CD660[];
extern int D_001CD4A8[];
extern int D_001CD428[];
extern unsigned char D_002F4608[];
extern int D_001CD438[];
extern void func_0B29B0(void *value);

void func_0B29D0(int i)
{
    func_0B29B0((void *)2);
    D_001CD430[i] = 0;
    D_001CD658[i] = 1;
    D_001CD660[i] = 0;
    D_001CD4A8[i] = 0;
    D_001CD428[i] = 0;
    D_002F4608[i * 0x100] = 0;
    D_001CD438[i] = 0;
}
