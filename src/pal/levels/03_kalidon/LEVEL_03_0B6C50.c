/* RAC5 role
 * Symbol: func_0B6C50
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B7058, func_0B6F30 and func_0B6DD0 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B7908
 */
extern void func_0B7058(int, int);
extern void func_0B6F30(int, int);
extern void func_0B6DD0(int, int);

void func_0B6C50(void)
{
    unsigned int i = 0;
    do {
        func_0B7058(i, 0x4b);
        func_0B6F30(i, 0x4b);
        func_0B6DD0(i, 0x4b);
        i++;
    } while (i == 0);
}
