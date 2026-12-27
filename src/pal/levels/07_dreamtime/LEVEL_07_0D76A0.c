/* RAC5 role
 * Symbol: func_0D76A0
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0BE5F0 calls this wrapper. func_0A7E30 selects the slot and
 *   func_0A80C8 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D8500
 */
extern void func_0A7E30(int, unsigned int, int, int);

void func_0D76A0(void)
{
    func_0A7E30(0, 0xff000000u, 0x26, 2);
}
