/* RAC5 role
 * Symbol: func_0E05F8
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0C74B8 calls this wrapper. func_0B0728 selects the slot and
 *   func_0B09C0 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0E1458
 */
extern void func_0B0728(int, unsigned int, int, int);

void func_0E05F8(void)
{
    func_0B0728(0, 0xff000000u, 0x26, 2);
}
