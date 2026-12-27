/* RAC5 role
 * Symbol: func_0CFF40
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0B6E90 calls this wrapper. func_0A0600 selects the slot and
 *   func_0A0898 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0D0D90
 */
extern void func_0A0600(int, unsigned int, int, int);

void func_0CFF40(void)
{
    func_0A0600(0, 0xff000000u, 0x26, 2);
}
