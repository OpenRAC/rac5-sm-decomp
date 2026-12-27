/* RAC5 role
 * Symbol: func_0C1390
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_1286F8 tests MEMCARD_Busy. A zero result from func_0D03C0 then allows
 *   func_12B270 and func_12B210 to run.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C20B8
 */
extern int func_1286F8(int a0);
extern void func_0D08E0(int a0);
extern unsigned int func_0D03C0(void);
extern void func_12B270(char *record);
extern void func_12B210(char *record);

void func_0C1390(char *o)
{
    if (func_1286F8(1) != 0) {
        func_0D08E0(0x14);
    } else if (func_0D03C0() == 0) {
        func_12B270(o);
        func_12B210(o);
    }
}
