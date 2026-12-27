/* RAC5 role
 * Symbol: func_0B1738
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B1B40, func_0B1A18 and func_0B18B8 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B23E0
 */
extern void func_0B1B40(int, int);
extern void func_0B1A18(int, int);
extern void func_0B18B8(int, int);

void func_0B1738(void)
{
    unsigned int i = 0;
    do {
        func_0B1B40(i, 0x4b);
        func_0B1A18(i, 0x4b);
        func_0B18B8(i, 0x4b);
        i++;
    } while (i == 0);
}
