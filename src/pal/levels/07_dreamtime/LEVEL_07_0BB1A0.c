/* RAC5 role
 * Symbol: func_0BB1A0
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0BB180 the first byte of the 256-byte buffer is zero and
 *   D_00210CD8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0BBE58
 */
extern unsigned char D_00210CD8[];
extern unsigned char D_00210AB0[];
extern unsigned char D_00210CE0[];
extern int D_00210B28[];
extern int D_00210AA8[];
extern unsigned char D_0033E048[];
extern int D_00210AB8[];
extern void func_0BB180(void *value);

void func_0BB1A0(int i)
{
    func_0BB180((void *)2);
    D_00210AB0[i] = 0;
    D_00210CD8[i] = 1;
    D_00210CE0[i] = 0;
    D_00210B28[i] = 0;
    D_00210AA8[i] = 0;
    D_0033E048[i * 0x100] = 0;
    D_00210AB8[i] = 0;
}
