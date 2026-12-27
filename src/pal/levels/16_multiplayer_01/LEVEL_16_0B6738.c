/* RAC5 role
 * Symbol: func_0B6738
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_10FA78 tests MEMCARD_Busy. A zero result from func_0C6160 then allows
 *   func_111E40 and func_111DE0 to run.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7430
 */
extern int func_10FA78(int a0);
extern void func_0C6680(int a0);
extern unsigned int func_0C6160(void);
extern void func_111E40(char *record);
extern void func_111DE0(char *record);

void func_0B6738(char *o)
{
    if (func_10FA78(1) != 0) {
        func_0C6680(0x14);
    } else if (func_0C6160() == 0) {
        func_111E40(o);
        func_111DE0(o);
    }
}
