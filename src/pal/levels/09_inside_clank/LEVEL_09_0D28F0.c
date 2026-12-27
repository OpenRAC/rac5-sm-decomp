/* RAC5 role
 * Symbol: func_0D28F0
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0B9840 calls this wrapper. func_0A30E0 selects the slot and
 *   func_0A3378 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D3750
 */
extern void func_0A30E0(int, unsigned int, int, int);

void func_0D28F0(void)
{
    func_0A30E0(0, 0xff000000u, 0x26, 2);
}
