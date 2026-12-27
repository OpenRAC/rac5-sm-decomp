/* RAC5 role
 * Symbol: func_0A8110
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_0F1AC0 tests MEMCARD_Busy. A zero result from func_0B70A8 then allows
 *   func_0F4638 and func_0F45D8 to run.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A8DE8
 */
extern int func_0F1AC0(int a0);
extern void func_0B75C8(int a0);
extern unsigned int func_0B70A8(void);
extern void func_0F4638(char *record);
extern void func_0F45D8(char *record);

void func_0A8110(char *o)
{
    if (func_0F1AC0(1) != 0) {
        func_0B75C8(0x14);
    } else if (func_0B70A8() == 0) {
        func_0F4638(o);
        func_0F45D8(o);
    }
}
