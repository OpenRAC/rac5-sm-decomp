/* RAC5 role
 * Symbol: func_0D5640
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0BC590 calls this wrapper. func_0A5E30 selects the slot and
 *   func_0A60C8 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D64A0
 */
extern void func_0A5E30(int, unsigned int, int, int);

void func_0D5640(void)
{
    func_0A5E30(0, 0xff000000u, 0x26, 2);
}
