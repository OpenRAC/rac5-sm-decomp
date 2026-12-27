/* RAC5 role
 * Symbol: func_0C8F08
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_130A58 tests MEMCARD_Busy. A zero result from func_0D7EA8 then allows
 *   func_1335F0 and func_133590 to run.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9C90
 */
extern int func_130A58(int a0);
extern void func_0D83C8(int a0);
extern unsigned int func_0D7EA8(void);
extern void func_1335F0(char *record);
extern void func_133590(char *record);

void func_0C8F08(char *o)
{
    if (func_130A58(1) != 0) {
        func_0D83C8(0x14);
    } else if (func_0D7EA8() == 0) {
        func_1335F0(o);
        func_133590(o);
    }
}
