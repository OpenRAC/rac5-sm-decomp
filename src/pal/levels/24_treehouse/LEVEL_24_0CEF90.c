/* RAC5 role
 * Symbol: func_0CEF90
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0B5E58 calls this wrapper. func_09F6A8 selects the slot and
 *   func_09F940 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0CFD90
 */
extern void func_09F6A8(int, unsigned int, int, int);

void func_0CEF90(void)
{
    func_09F6A8(0, 0xff000000u, 0x26, 2);
}
