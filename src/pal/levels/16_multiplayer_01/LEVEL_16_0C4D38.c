/* RAC5 role
 * Symbol: func_0C4D38
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0AB998 calls this wrapper. func_094F70 selects the slot and
 *   func_095258 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C5B08
 */
extern void func_094F70(int, unsigned int, int, int);

void func_0C4D38(void)
{
    func_094F70(0, 0xff000000u, 0x26, 2);
}
