/* RAC5 role
 * Symbol: func_0C23C8
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_1292C8 tests MEMCARD_Busy. A zero result from func_0D1368 then allows
 *   func_12BE40 and func_12BDE0 to run.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3140
 */
extern int func_1292C8(int a0);
extern void func_0D1888(int a0);
extern unsigned int func_0D1368(void);
extern void func_12BE40(char *record);
extern void func_12BDE0(char *record);

void func_0C23C8(char *o)
{
    if (func_1292C8(1) != 0) {
        func_0D1888(0x14);
    } else if (func_0D1368() == 0) {
        func_12BE40(o);
        func_12BDE0(o);
    }
}
