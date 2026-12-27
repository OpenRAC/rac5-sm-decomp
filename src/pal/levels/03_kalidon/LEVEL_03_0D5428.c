/* RAC5 role
 * Symbol: func_0D5428
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0BC378 calls this wrapper. func_0A5BB0 selects the slot and
 *   func_0A5E48 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D6288
 */
extern void func_0A5BB0(int, unsigned int, int, int);

void func_0D5428(void)
{
    func_0A5BB0(0, 0xff000000u, 0x26, 2);
}
