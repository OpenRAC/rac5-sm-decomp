/* RAC5 role
 * Symbol: func_0ADC30
 * Name: RequestHudPanels
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Requests three timed panels for player zero with a duration argument of 75
 *   each.
 * Evidence: func_0AE038, func_0ADF10 and func_0ADDB0 share the index. The loop ends as
 *   soon as it advances to one.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AE878
 */
extern void func_0AE038(int, int);
extern void func_0ADF10(int, int);
extern void func_0ADDB0(int, int);

void func_0ADC30(void)
{
    unsigned int i = 0;
    do {
        func_0AE038(i, 0x4b);
        func_0ADF10(i, 0x4b);
        func_0ADDB0(i, 0x4b);
        i++;
    } while (i == 0);
}
