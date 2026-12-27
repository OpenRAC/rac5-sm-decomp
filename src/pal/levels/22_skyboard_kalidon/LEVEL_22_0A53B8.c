/* RAC5 role
 * Symbol: func_0A53B8
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0A57C0, func_0A5698 and func_0A5538 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A6000
 */
extern void func_0A57C0(int, int);
extern void func_0A5698(int, int);
extern void func_0A5538(int, int);

void func_0A53B8(void)
{
    unsigned int i = 0;
    do {
        func_0A57C0(i, 0x4b);
        func_0A5698(i, 0x4b);
        func_0A5538(i, 0x4b);
        i++;
    } while (i == 0);
}
