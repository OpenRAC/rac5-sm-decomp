/* RAC5 role
 * Symbol: func_0AF268
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_095EC8 calls this wrapper. func_07F668 selects the slot and
 *   func_07F950 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0AFFC8
 */
extern void func_07F668(int, unsigned int, int, int);

void func_0AF268(void)
{
    func_07F668(0, 0xff000000u, 0x26, 2);
}
