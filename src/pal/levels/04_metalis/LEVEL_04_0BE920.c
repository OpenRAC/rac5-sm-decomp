/* RAC5 role
 * Symbol: func_0BE920
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0BE900 the first byte of the 256-byte buffer is zero and
 *   D_00215E98 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BF5D8
 */
extern unsigned char D_00215E98[];
extern unsigned char D_00215C70[];
extern unsigned char D_00215EA0[];
extern int D_00215CE8[];
extern int D_00215C68[];
extern unsigned char D_00342F48[];
extern int D_00215C78[];
extern void func_0BE900(void *value);

void func_0BE920(int i)
{
    func_0BE900((void *)2);
    D_00215C70[i] = 0;
    D_00215E98[i] = 1;
    D_00215EA0[i] = 0;
    D_00215CE8[i] = 0;
    D_00215C68[i] = 0;
    D_00342F48[i * 0x100] = 0;
    D_00215C78[i] = 0;
}
