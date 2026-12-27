/* RAC5 role
 * Symbol: func_0A8190
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0A8170 the first byte of the 256-byte buffer is zero and
 *   D_001AAA58 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A8DE0
 */
extern unsigned char D_001AAA58[];
extern unsigned char D_001AA830[];
extern unsigned char D_001AAA60[];
extern int D_001AA8A8[];
extern int D_001AA828[];
extern unsigned char D_00276688[];
extern int D_001AA838[];
extern void func_0A8170(void *value);

void func_0A8190(int i)
{
    func_0A8170((void *)2);
    D_001AA830[i] = 0;
    D_001AAA58[i] = 1;
    D_001AAA60[i] = 0;
    D_001AA8A8[i] = 0;
    D_001AA828[i] = 0;
    D_00276688[i * 0x100] = 0;
    D_001AA838[i] = 0;
}
