/* RAC5 role
 * Symbol: func_0926C0
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0926A0 the first byte of the 256-byte buffer is zero and
 *   D_0010D138 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0932A0
 */
extern unsigned char D_0010D138[];
extern unsigned char D_0010CF10[];
extern unsigned char D_0010D140[];
extern int D_0010CF88[];
extern int D_0010CF08[];
extern unsigned char D_00199EC8[];
extern int D_0010CF18[];
extern void func_0926A0(void *value);

void func_0926C0(int i)
{
    func_0926A0((void *)2);
    D_0010CF10[i] = 0;
    D_0010D138[i] = 1;
    D_0010D140[i] = 0;
    D_0010CF88[i] = 0;
    D_0010CF08[i] = 0;
    D_00199EC8[i * 0x100] = 0;
    D_0010CF18[i] = 0;
}
