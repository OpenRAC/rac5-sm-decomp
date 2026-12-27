/* RAC5 role
 * Symbol: func_0B76E8
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B76C8 the first byte of the 256-byte buffer is zero and
 *   D_001EBD58 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B8390
 */
extern unsigned char D_001EBD58[];
extern unsigned char D_001EBB30[];
extern unsigned char D_001EBD60[];
extern int D_001EBBA8[];
extern int D_001EBB28[];
extern unsigned char D_00314608[];
extern int D_001EBB38[];
extern void func_0B76C8(void *value);

void func_0B76E8(int i)
{
    func_0B76C8((void *)2);
    D_001EBB30[i] = 0;
    D_001EBD58[i] = 1;
    D_001EBD60[i] = 0;
    D_001EBBA8[i] = 0;
    D_001EBB28[i] = 0;
    D_00314608[i * 0x100] = 0;
    D_001EBB38[i] = 0;
}
