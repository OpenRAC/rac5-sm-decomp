/* RAC5 role
 * Symbol: func_0B6E68
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B7270, func_0B7148 and func_0B6FE8 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B7B20
 */
extern void func_0B7270(int, int);
extern void func_0B7148(int, int);
extern void func_0B6FE8(int, int);

void func_0B6E68(void)
{
    unsigned int i = 0;
    do {
        func_0B7270(i, 0x4b);
        func_0B7148(i, 0x4b);
        func_0B6FE8(i, 0x4b);
        i++;
    } while (i == 0);
}
