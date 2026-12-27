/* RAC5 role
 * Symbol: func_0A0C68
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_0E2860 tests MEMCARD_Busy. A zero result from func_0B0690 then allows
 *   func_0E4C28 and func_0E4BC8 to run.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A18F0
 */
extern int func_0E2860(int a0);
extern void func_0B0BB0(int a0);
extern unsigned int func_0B0690(void);
extern void func_0E4C28(char *record);
extern void func_0E4BC8(char *record);

void func_0A0C68(char *o)
{
    if (func_0E2860(1) != 0) {
        func_0B0BB0(0x14);
    } else if (func_0B0690() == 0) {
        func_0E4C28(o);
        func_0E4BC8(o);
    }
}
