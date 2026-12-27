/* RAC5 role
 * Symbol: func_017AF0
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_0205B8 tests MEMCARD_Busy. A zero result from func_013C00 then allows
 *   func_022A30 and func_0229D0 to run.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018C68
 */
extern int func_0205B8(int a0);
extern void func_014118(int a0);
extern unsigned int func_013C00(void);
extern void func_022A30(char *record);
extern void func_0229D0(char *record);

void func_017AF0(char *o)
{
    if (func_0205B8(1) != 0) {
        func_014118(0x14);
    } else if (func_013C00() == 0) {
        func_022A30(o);
        func_0229D0(o);
    }
}
