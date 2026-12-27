/* RAC5 role
 * Symbol: func_0BFA50
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0BFA30 the first byte of the 256-byte buffer is zero and
 *   D_00211998 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0C0708
 */
extern unsigned char D_00211998[];
extern unsigned char D_00211770[];
extern unsigned char D_002119A0[];
extern int D_002117E8[];
extern int D_00211768[];
extern unsigned char D_0033FC48[];
extern int D_00211778[];
extern void func_0BFA30(void *value);

void func_0BFA50(int i)
{
    func_0BFA30((void *)2);
    D_00211770[i] = 0;
    D_00211998[i] = 1;
    D_002119A0[i] = 0;
    D_002117E8[i] = 0;
    D_00211768[i] = 0;
    D_0033FC48[i * 0x100] = 0;
    D_00211778[i] = 0;
}
