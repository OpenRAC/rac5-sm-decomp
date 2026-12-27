/* RAC5 role
 * Symbol: func_0C4030
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0C4010 the first byte of the 256-byte buffer is zero and
 *   D_00245898 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C4CE8
 */
extern unsigned char D_00245898[];
extern unsigned char D_00245670[];
extern unsigned char D_002458A0[];
extern int D_002456E8[];
extern int D_00245668[];
extern unsigned char D_003779C8[];
extern int D_00245678[];
extern void func_0C4010(void *value);

void func_0C4030(int i)
{
    func_0C4010((void *)2);
    D_00245670[i] = 0;
    D_00245898[i] = 1;
    D_002458A0[i] = 0;
    D_002456E8[i] = 0;
    D_00245668[i] = 0;
    D_003779C8[i * 0x100] = 0;
    D_00245678[i] = 0;
}
