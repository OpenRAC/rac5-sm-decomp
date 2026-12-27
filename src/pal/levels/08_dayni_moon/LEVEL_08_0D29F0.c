/* RAC5 role
 * Symbol: func_0D29F0
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_144130 tests MEMCARD_Busy. A zero result from func_0E1A28 then allows
 *   func_146CA8 and func_146C48 to run.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3778
 */
extern int func_144130(int a0);
extern void func_0E1F48(int a0);
extern unsigned int func_0E1A28(void);
extern void func_146CA8(char *record);
extern void func_146C48(char *record);

void func_0D29F0(char *o)
{
    if (func_144130(1) != 0) {
        func_0E1F48(0x14);
    } else if (func_0E1A28() == 0) {
        func_146CA8(o);
        func_146C48(o);
    }
}
