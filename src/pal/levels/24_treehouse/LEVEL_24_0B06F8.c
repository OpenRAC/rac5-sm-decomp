/* RAC5 role
 * Symbol: func_0B06F8
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B0B00, func_0B09D8 and func_0B0878 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B1350
 */
extern void func_0B0B00(int, int);
extern void func_0B09D8(int, int);
extern void func_0B0878(int, int);

void func_0B06F8(void)
{
    unsigned int i = 0;
    do {
        func_0B0B00(i, 0x4b);
        func_0B09D8(i, 0x4b);
        func_0B0878(i, 0x4b);
        i++;
    } while (i == 0);
}
