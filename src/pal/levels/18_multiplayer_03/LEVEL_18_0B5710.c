/* RAC5 role
 * Symbol: func_0B5710
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_10E728 tests MEMCARD_Busy. A zero result from func_0C5138 then allows
 *   func_110AF0 and func_110A90 to run.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6408
 */
extern int func_10E728(int a0);
extern void func_0C5658(int a0);
extern unsigned int func_0C5138(void);
extern void func_110AF0(char *record);
extern void func_110A90(char *record);

void func_0B5710(char *o)
{
    if (func_10E728(1) != 0) {
        func_0C5658(0x14);
    } else if (func_0C5138() == 0) {
        func_110AF0(o);
        func_110A90(o);
    }
}
