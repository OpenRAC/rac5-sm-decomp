/* RAC5 role
 * Symbol: func_0C1D58
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0C2160, func_0C2038 and func_0C1ED8 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C2A10
 */
extern void func_0C2160(int, int);
extern void func_0C2038(int, int);
extern void func_0C1ED8(int, int);

void func_0C1D58(void)
{
    unsigned int i = 0;
    do {
        func_0C2160(i, 0x4b);
        func_0C2038(i, 0x4b);
        func_0C1ED8(i, 0x4b);
        i++;
    } while (i == 0);
}
