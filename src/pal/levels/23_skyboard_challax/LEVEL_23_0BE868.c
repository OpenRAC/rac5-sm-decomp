/* RAC5 role
 * Symbol: func_0BE868
 * Name: WaitForCardCheck
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Keep the notice at page level 20 while the card is busy. Finish the step once
 *   the prompt is inactive.
 * Evidence: func_124370 tests MEMCARD_Busy. A zero result from func_0CD898 then allows
 *   func_126EE8 and func_126E88 to run.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF580
 */
extern int func_124370(int a0);
extern void func_0CDDB8(int a0);
extern unsigned int func_0CD898(void);
extern void func_126EE8(char *record);
extern void func_126E88(char *record);

void func_0BE868(char *o)
{
    if (func_124370(1) != 0) {
        func_0CDDB8(0x14);
    } else if (func_0CD898() == 0) {
        func_126EE8(o);
        func_126E88(o);
    }
}
