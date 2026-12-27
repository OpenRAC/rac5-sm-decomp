/* RAC5 role
 * Symbol: func_0C9B28
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_135BF8 tests MEMCARD_Busy. A zero result from func_0D8AC8 then allows
 *   func_138770 and func_138710 to run.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA8B0
 */
extern int func_135BF8(int a0);
extern void func_0D8FE8(int a0);
extern unsigned int func_0D8AC8(void);
extern void func_138770(char *record);
extern void func_138710(char *record);

void func_0C9B28(char *o)
{
    if (func_135BF8(1) != 0) {
        func_0D8FE8(0x14);
    } else if (func_0D8AC8() == 0) {
        func_138770(o);
        func_138710(o);
    }
}
