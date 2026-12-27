/* RAC5 role
 * Symbol: func_0B3A40
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B3A20 the first byte of the 256-byte buffer is zero and
 *   D_001EB8D8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B46E8
 */
extern unsigned char D_001EB8D8[];
extern unsigned char D_001EB6B0[];
extern unsigned char D_001EB8E0[];
extern int D_001EB728[];
extern int D_001EB6A8[];
extern unsigned char D_003154C8[];
extern int D_001EB6B8[];
extern void func_0B3A20(void *value);

void func_0B3A40(int i)
{
    func_0B3A20((void *)2);
    D_001EB6B0[i] = 0;
    D_001EB8D8[i] = 1;
    D_001EB8E0[i] = 0;
    D_001EB728[i] = 0;
    D_001EB6A8[i] = 0;
    D_003154C8[i * 0x100] = 0;
    D_001EB6B8[i] = 0;
}
