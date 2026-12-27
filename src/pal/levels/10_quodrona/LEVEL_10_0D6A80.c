/* RAC5 role
 * Symbol: func_0D6A80
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0BD8E0 calls this wrapper. func_0A6F48 selects the slot and
 *   func_0A71E0 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D78E0
 */
extern void func_0A6F48(int, unsigned int, int, int);

void func_0D6A80(void)
{
    func_0A6F48(0, 0xff000000u, 0x26, 2);
}
