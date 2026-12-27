/* RAC5 role
 * Symbol: func_0BA488
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_0BA468 the first byte of the 256-byte buffer is zero and
 *   D_002059D8 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0BB140
 */
extern unsigned char D_002059D8[];
extern unsigned char D_002057B0[];
extern unsigned char D_002059E0[];
extern int D_00205828[];
extern int D_002057A8[];
extern unsigned char D_00331B48[];
extern int D_002057B8[];
extern void func_0BA468(void *value);

void func_0BA488(int i)
{
    func_0BA468((void *)2);
    D_002057B0[i] = 0;
    D_002059D8[i] = 1;
    D_002059E0[i] = 0;
    D_00205828[i] = 0;
    D_002057A8[i] = 0;
    D_00331B48[i * 0x100] = 0;
    D_002057B8[i] = 0;
}
