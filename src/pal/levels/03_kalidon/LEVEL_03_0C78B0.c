/* RAC5 role
 * Symbol: func_0C78B0
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_130FC0 tests MEMCARD_Busy. A zero result from func_0D6850 then allows
 *   func_133B38 and func_133AD8 to run.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8638
 */
extern int func_130FC0(int a0);
extern void func_0D6D70(int a0);
extern unsigned int func_0D6850(void);
extern void func_133B38(char *record);
extern void func_133AD8(char *record);

void func_0C78B0(char *o)
{
    if (func_130FC0(1) != 0) {
        func_0D6D70(0x14);
    } else if (func_0D6850() == 0) {
        func_133B38(o);
        func_133AD8(o);
    }
}
