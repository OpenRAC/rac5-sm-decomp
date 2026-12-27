/* RAC5 role
 * Symbol: func_0CE3D8
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_138FA8 tests MEMCARD_Busy. A zero result from func_0DD3F8 then allows
 *   func_13BB20 and func_13BAC0 to run.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF160
 */
extern int func_138FA8(int a0);
extern void func_0DD918(int a0);
extern unsigned int func_0DD3F8(void);
extern void func_13BB20(char *record);
extern void func_13BAC0(char *record);

void func_0CE3D8(char *o)
{
    if (func_138FA8(1) != 0) {
        func_0DD918(0x14);
    } else if (func_0DD3F8() == 0) {
        func_13BB20(o);
        func_13BAC0(o);
    }
}
