/* RAC5 role
 * Symbol: func_0C6070
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_12E570 tests MEMCARD_Busy. A zero result from func_0D5010 then allows
 *   func_1310E8 and func_131088 to run.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6DE8
 */
extern int func_12E570(int a0);
extern void func_0D5530(int a0);
extern unsigned int func_0D5010(void);
extern void func_1310E8(char *record);
extern void func_131088(char *record);

void func_0C6070(char *o)
{
    if (func_12E570(1) != 0) {
        func_0D5530(0x14);
    } else if (func_0D5010() == 0) {
        func_1310E8(o);
        func_131088(o);
    }
}
