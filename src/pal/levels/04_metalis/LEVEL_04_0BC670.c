/* RAC5 role
 * Symbol: func_0BC670
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0BCA78, func_0BC950 and func_0BC7F0 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BD328
 */
extern void func_0BCA78(int, int);
extern void func_0BC950(int, int);
extern void func_0BC7F0(int, int);

void func_0BC670(void)
{
    unsigned int i = 0;
    do {
        func_0BCA78(i, 0x4b);
        func_0BC950(i, 0x4b);
        func_0BC7F0(i, 0x4b);
        i++;
    } while (i == 0);
}
