/* RAC5 role
 * Symbol: func_0A7168
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0A7148 the first byte of the 256-byte buffer is zero and
 *   D_001ABED8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A7DB8
 */
extern unsigned char D_001ABED8[];
extern unsigned char D_001ABCB0[];
extern unsigned char D_001ABEE0[];
extern int D_001ABD28[];
extern int D_001ABCA8[];
extern unsigned char D_00276A08[];
extern int D_001ABCB8[];
extern void func_0A7148(void *value);

void func_0A7168(int i)
{
    func_0A7148((void *)2);
    D_001ABCB0[i] = 0;
    D_001ABED8[i] = 1;
    D_001ABEE0[i] = 0;
    D_001ABD28[i] = 0;
    D_001ABCA8[i] = 0;
    D_00276A08[i * 0x100] = 0;
    D_001ABCB8[i] = 0;
}
