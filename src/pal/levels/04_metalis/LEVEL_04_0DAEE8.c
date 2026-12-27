/* RAC5 role
 * Symbol: func_0DAEE8
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0C1DA8 calls this wrapper. func_0AB040 selects the slot and
 *   func_0AB2D8 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0DBD48
 */
extern void func_0AB040(int, unsigned int, int, int);

void func_0DAEE8(void)
{
    func_0AB040(0, 0xff000000u, 0x26, 2);
}
