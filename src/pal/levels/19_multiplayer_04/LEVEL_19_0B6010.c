/* RAC5 role
 * Symbol: func_0B6010
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_110118 tests MEMCARD_Busy. A zero result from func_0C5A38 then allows
 *   func_1124E0 and func_112480 to run.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6D08
 */
extern int func_110118(int a0);
extern void func_0C5F58(int a0);
extern unsigned int func_0C5A38(void);
extern void func_1124E0(char *record);
extern void func_112480(char *record);

void func_0B6010(char *o)
{
    if (func_110118(1) != 0) {
        func_0C5F58(0x14);
    } else if (func_0C5A38() == 0) {
        func_1124E0(o);
        func_112480(o);
    }
}
