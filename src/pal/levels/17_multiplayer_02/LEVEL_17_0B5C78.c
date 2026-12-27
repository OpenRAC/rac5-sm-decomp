/* RAC5 role
 * Symbol: func_0B5C78
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_10EFF0 tests MEMCARD_Busy. A zero result from func_0C56A0 then allows
 *   func_1113B8 and func_111358 to run.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6970
 */
extern int func_10EFF0(int a0);
extern void func_0C5BC0(int a0);
extern unsigned int func_0C56A0(void);
extern void func_1113B8(char *record);
extern void func_111358(char *record);

void func_0B5C78(char *o)
{
    if (func_10EFF0(1) != 0) {
        func_0C5BC0(0x14);
    } else if (func_0C56A0() == 0) {
        func_1113B8(o);
        func_111358(o);
    }
}
