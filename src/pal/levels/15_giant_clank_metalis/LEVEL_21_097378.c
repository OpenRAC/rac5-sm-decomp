/* RAC5 role
 * Symbol: func_097378
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_097830, func_097658 and func_0974F8 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x097F80
 */
extern void func_097830(int, int);
extern void func_097658(int, int);
extern void func_0974F8(int, int);

void func_097378(void)
{
    unsigned int i = 0;
    do {
        func_097830(i, 0x4b);
        func_097658(i, 0x4b);
        func_0974F8(i, 0x4b);
        i++;
    } while (i == 0);
}
