/* RAC5 role
 * Symbol: func_0B8EC8
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B92D0, func_0B91A8 and func_0B9048 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B9B80
 */
extern void func_0B92D0(int, int);
extern void func_0B91A8(int, int);
extern void func_0B9048(int, int);

void func_0B8EC8(void)
{
    unsigned int i = 0;
    do {
        func_0B92D0(i, 0x4b);
        func_0B91A8(i, 0x4b);
        func_0B9048(i, 0x4b);
        i++;
    } while (i == 0);
}
