/* RAC5 role
 * Symbol: func_0C4D78
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_12BB90 tests MEMCARD_Busy. A zero result from func_0D3D18 then allows
 *   func_12E708 and func_12E6A8 to run.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5B00
 */
extern int func_12BB90(int a0);
extern void func_0D4238(int a0);
extern unsigned int func_0D3D18(void);
extern void func_12E708(char *record);
extern void func_12E6A8(char *record);

void func_0C4D78(char *o)
{
    if (func_12BB90(1) != 0) {
        func_0D4238(0x14);
    } else if (func_0D3D18() == 0) {
        func_12E708(o);
        func_12E6A8(o);
    }
}
