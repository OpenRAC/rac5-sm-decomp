/* RAC5 role
 * Symbol: func_0A76D0
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0A76B0 the first byte of the 256-byte buffer is zero and
 *   D_0019E058 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A8320
 */
extern unsigned char D_0019E058[];
extern unsigned char D_0019DE30[];
extern unsigned char D_0019E060[];
extern int D_0019DEA8[];
extern int D_0019DE28[];
extern unsigned char D_00267988[];
extern int D_0019DE38[];
extern void func_0A76B0(void *value);

void func_0A76D0(int i)
{
    func_0A76B0((void *)2);
    D_0019DE30[i] = 0;
    D_0019E058[i] = 1;
    D_0019E060[i] = 0;
    D_0019DEA8[i] = 0;
    D_0019DE28[i] = 0;
    D_00267988[i * 0x100] = 0;
    D_0019DE38[i] = 0;
}
