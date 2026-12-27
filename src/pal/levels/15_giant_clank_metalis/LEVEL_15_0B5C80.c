/* RAC5 role
 * Symbol: func_0B5C80
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_09CBD8 calls this wrapper. func_0866F8 selects the slot and
 *   func_086990 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0B6A30
 */
extern void func_0866F8(int, unsigned int, int, int);

void func_0B5C80(void)
{
    func_0866F8(0, 0xff000000u, 0x26, 2);
}
