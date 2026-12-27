/* RAC5 role
 * Symbol: func_0B80E8
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0B8570, func_0B83C8 and func_0B8268 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B8DA0
 */
extern void func_0B8570(int, int);
extern void func_0B83C8(int, int);
extern void func_0B8268(int, int);

void func_0B80E8(void)
{
    unsigned int i = 0;
    do {
        func_0B8570(i, 0x4b);
        func_0B83C8(i, 0x4b);
        func_0B8268(i, 0x4b);
        i++;
    } while (i == 0);
}
