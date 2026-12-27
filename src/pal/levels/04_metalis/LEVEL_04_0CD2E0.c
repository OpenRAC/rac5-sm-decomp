/* RAC5 role
 * Symbol: func_0CD2E0
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_13F078 tests MEMCARD_Busy. A zero result from func_0DC318 then allows
 *   func_141BF0 and func_141B90 to run.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE068
 */
extern int func_13F078(int a0);
extern void func_0DC838(int a0);
extern unsigned int func_0DC318(void);
extern void func_141BF0(char *record);
extern void func_141B90(char *record);

void func_0CD2E0(char *o)
{
    if (func_13F078(1) != 0) {
        func_0DC838(0x14);
    } else if (func_0DC318() == 0) {
        func_141BF0(o);
        func_141B90(o);
    }
}
