/* RAC5 role
 * Symbol: func_0C4278
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0AAED8 calls this wrapper. func_094468 selects the slot and
 *   func_094750 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C5048
 */
extern void func_094468(int, unsigned int, int, int);

void func_0C4278(void)
{
    func_094468(0, 0xff000000u, 0x26, 2);
}
