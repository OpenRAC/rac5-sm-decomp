/* RAC5 role
 * Symbol: func_0B4118
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B4520, func_0B43F8 and func_0B4298 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B4DD0
 */
extern void func_0B4520(int, int);
extern void func_0B43F8(int, int);
extern void func_0B4298(int, int);

void func_0B4118(void)
{
    unsigned int i = 0;
    do {
        func_0B4520(i, 0x4b);
        func_0B43F8(i, 0x4b);
        func_0B4298(i, 0x4b);
        i++;
    } while (i == 0);
}
