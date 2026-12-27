/* RAC5 role
 * Symbol: func_0CC470
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0B3330 calls this wrapper. func_09CB70 selects the slot and
 *   func_09CE30 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0CD260
 */
extern void func_09CB70(int, unsigned int, int, int);

void func_0CC470(void)
{
    func_09CB70(0, 0xff000000u, 0x26, 2);
}
