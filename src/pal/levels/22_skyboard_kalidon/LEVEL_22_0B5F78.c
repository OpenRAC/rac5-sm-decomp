/* RAC5 role
 * Symbol: func_0B5F78
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_10A0C8 tests MEMCARD_Busy. A zero result from func_0C4FA8 then allows
 *   func_10CC40 and func_10CBE0 to run.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6C90
 */
extern int func_10A0C8(int a0);
extern void func_0C54C8(int a0);
extern unsigned int func_0C4FA8(void);
extern void func_10CC40(char *record);
extern void func_10CBE0(char *record);

void func_0B5F78(char *o)
{
    if (func_10A0C8(1) != 0) {
        func_0C54C8(0x14);
    } else if (func_0C4FA8() == 0) {
        func_10CC40(o);
        func_10CBE0(o);
    }
}
