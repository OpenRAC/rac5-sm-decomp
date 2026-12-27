/* RAC5 role
 * Symbol: func_0B63F0
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B63D0 the first byte of the 256-byte buffer is zero and
 *   D_001E67D8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B70A8
 */
extern unsigned char D_001E67D8[];
extern unsigned char D_001E65B0[];
extern unsigned char D_001E67E0[];
extern int D_001E6628[];
extern int D_001E65A8[];
extern unsigned char D_0030FEC8[];
extern int D_001E65B8[];
extern void func_0B63D0(void *value);

void func_0B63F0(int i)
{
    func_0B63D0((void *)2);
    D_001E65B0[i] = 0;
    D_001E67D8[i] = 1;
    D_001E67E0[i] = 0;
    D_001E6628[i] = 0;
    D_001E65A8[i] = 0;
    D_0030FEC8[i * 0x100] = 0;
    D_001E65B8[i] = 0;
}
