/* RAC5 role
 * Symbol: func_0A7A68
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0A7A48 the first byte of the 256-byte buffer is zero and
 *   D_001ABBD8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A86B8
 */
extern unsigned char D_001ABBD8[];
extern unsigned char D_001AB9B0[];
extern unsigned char D_001ABBE0[];
extern int D_001ABA28[];
extern int D_001AB9A8[];
extern unsigned char D_00276808[];
extern int D_001AB9B8[];
extern void func_0A7A48(void *value);

void func_0A7A68(int i)
{
    func_0A7A48((void *)2);
    D_001AB9B0[i] = 0;
    D_001ABBD8[i] = 1;
    D_001ABBE0[i] = 0;
    D_001ABA28[i] = 0;
    D_001AB9A8[i] = 0;
    D_00276808[i * 0x100] = 0;
    D_001AB9B8[i] = 0;
}
