/* RAC5 role
 * Symbol: func_0C4610
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0AB270 calls this wrapper. func_094800 selects the slot and
 *   func_094AE8 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C53E0
 */
extern void func_094800(int, unsigned int, int, int);

void func_0C4610(void)
{
    func_094800(0, 0xff000000u, 0x26, 2);
}
