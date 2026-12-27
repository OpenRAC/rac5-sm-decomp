/* RAC5 role
 * Symbol: func_0AFED8
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0AFEB8 the first byte of the 256-byte buffer is zero and
 *   D_001CFDD8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B0B20
 */
extern unsigned char D_001CFDD8[];
extern unsigned char D_001CFBB0[];
extern unsigned char D_001CFDE0[];
extern int D_001CFC28[];
extern int D_001CFBA8[];
extern unsigned char D_002F9B88[];
extern int D_001CFBB8[];
extern void func_0AFEB8(void *value);

void func_0AFED8(int i)
{
    func_0AFEB8((void *)2);
    D_001CFBB0[i] = 0;
    D_001CFDD8[i] = 1;
    D_001CFDE0[i] = 0;
    D_001CFC28[i] = 0;
    D_001CFBA8[i] = 0;
    D_002F9B88[i * 0x100] = 0;
    D_001CFBB8[i] = 0;
}
