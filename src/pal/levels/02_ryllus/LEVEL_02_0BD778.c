/* RAC5 role
 * Symbol: func_0BD778
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0BDB80, func_0BDA58 and func_0BD8F8 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0BE430
 */
extern void func_0BDB80(int, int);
extern void func_0BDA58(int, int);
extern void func_0BD8F8(int, int);

void func_0BD778(void)
{
    unsigned int i = 0;
    do {
        func_0BDB80(i, 0x4b);
        func_0BDA58(i, 0x4b);
        func_0BD8F8(i, 0x4b);
        i++;
    } while (i == 0);
}
