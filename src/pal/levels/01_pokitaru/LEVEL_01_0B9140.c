/* RAC5 role
 * Symbol: func_0B9140
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B9120 the first byte of the 256-byte buffer is zero and
 *   D_001FC9D8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B9DF8
 */
extern unsigned char D_001FC9D8[];
extern unsigned char D_001FC7B0[];
extern unsigned char D_001FC9E0[];
extern int D_001FC828[];
extern int D_001FC7A8[];
extern unsigned char D_00328748[];
extern int D_001FC7B8[];
extern void func_0B9120(void *value);

void func_0B9140(int i)
{
    func_0B9120((void *)2);
    D_001FC7B0[i] = 0;
    D_001FC9D8[i] = 1;
    D_001FC9E0[i] = 0;
    D_001FC828[i] = 0;
    D_001FC7A8[i] = 0;
    D_00328748[i * 0x100] = 0;
    D_001FC7B8[i] = 0;
}
