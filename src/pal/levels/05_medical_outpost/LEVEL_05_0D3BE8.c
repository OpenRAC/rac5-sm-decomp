/* RAC5 role
 * Symbol: func_0D3BE8
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0BAB38 calls this wrapper. func_0A43F0 selects the slot and
 *   func_0A4688 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0D4A38
 */
extern void func_0A43F0(int, unsigned int, int, int);

void func_0D3BE8(void)
{
    func_0A43F0(0, 0xff000000u, 0x26, 2);
}
