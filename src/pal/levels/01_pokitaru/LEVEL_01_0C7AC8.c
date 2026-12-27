/* RAC5 role
 * Symbol: func_0C7AC8
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_132BF8 tests MEMCARD_Busy. A zero result from func_0D6A68 then allows
 *   func_135770 and func_135710 to run.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8850
 */
extern int func_132BF8(int a0);
extern void func_0D6F88(int a0);
extern unsigned int func_0D6A68(void);
extern void func_135770(char *record);
extern void func_135710(char *record);

void func_0C7AC8(char *o)
{
    if (func_132BF8(1) != 0) {
        func_0D6F88(0x14);
    } else if (func_0D6A68() == 0) {
        func_135770(o);
        func_135710(o);
    }
}
