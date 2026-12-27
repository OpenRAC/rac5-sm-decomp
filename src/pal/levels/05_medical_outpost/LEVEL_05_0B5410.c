/* RAC5 role
 * Symbol: func_0B5410
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B5818, func_0B56F0 and func_0B5590 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B60B8
 */
extern void func_0B5818(int, int);
extern void func_0B56F0(int, int);
extern void func_0B5590(int, int);

void func_0B5410(void)
{
    unsigned int i = 0;
    do {
        func_0B5818(i, 0x4b);
        func_0B56F0(i, 0x4b);
        func_0B5590(i, 0x4b);
        i++;
    } while (i == 0);
}
