/* RAC5 role
 * Symbol: func_099788
 * Name: ResetHudSlot
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Resets the shared display with mode 2 and clears the selected slot's flags
 *   and message. Leaves one flag enabled.
 * Evidence: After func_099768 the first byte of the 256-byte buffer is zero and
 *   D_00151658 is one. The flag's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x09A390
 */
extern unsigned char D_00151658[];
extern unsigned char D_00151430[];
extern unsigned char D_00151660[];
extern int D_001514A8[];
extern int D_00151428[];
extern unsigned char D_0023FF88[];
extern int D_00151438[];
extern void func_099768(void *value);

void func_099788(int i)
{
    func_099768((void *)2);
    D_00151430[i] = 0;
    D_00151658[i] = 1;
    D_00151660[i] = 0;
    D_001514A8[i] = 0;
    D_00151428[i] = 0;
    D_0023FF88[i * 0x100] = 0;
    D_00151438[i] = 0;
}
