/* RAC5 role
 * Symbol: func_0B8F28
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0B8F08 the first byte of the 256-byte buffer is zero and
 *   D_00215058 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B9BE0
 */
extern unsigned char D_00215058[];
extern unsigned char D_00214E30[];
extern unsigned char D_00215060[];
extern int D_00214EA8[];
extern int D_00214E28[];
extern unsigned char D_003435C8[];
extern int D_00214E38[];
extern void func_0B8F08(void *value);

void func_0B8F28(int i)
{
    func_0B8F08((void *)2);
    D_00214E30[i] = 0;
    D_00215058[i] = 1;
    D_00215060[i] = 0;
    D_00214EA8[i] = 0;
    D_00214E28[i] = 0;
    D_003435C8[i * 0x100] = 0;
    D_00214E38[i] = 0;
}
