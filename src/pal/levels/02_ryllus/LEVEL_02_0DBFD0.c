/* RAC5 role
 * Symbol: func_0DBFD0
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0C2EA0 calls this wrapper. func_0AC740 selects the slot and
 *   func_0AC9D8 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0DCE30
 */
extern void func_0AC740(int, unsigned int, int, int);

void func_0DBFD0(void)
{
    func_0AC740(0, 0xff000000u, 0x26, 2);
}
