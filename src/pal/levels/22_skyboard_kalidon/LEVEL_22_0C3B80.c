/* RAC5 role
 * Symbol: func_0C3B80
 * Name: SetBlackScreenFade
 * Kind: descriptive
 * Subsystem: Graphics / Screen fade
 * Confidence: high
 * Behavior: Sets fade slot zero to opaque black with parameters 38 and 2 on menu close.
 * Evidence: func_0AAA40 calls this wrapper. func_094410 selects the slot and
 *   func_0946D0 separates alpha from the color.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C4970
 */
extern void func_094410(int, unsigned int, int, int);

void func_0C3B80(void)
{
    func_094410(0, 0xff000000u, 0x26, 2);
}
