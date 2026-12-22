/* RAC5 role
 * Symbol: func_11B068
 * Name: DrawResultsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Results
 * Confidence: high
 * Behavior: Draws one of six result panels, chosen by the mode number in
 *   D_001B9994. Other mode numbers draw nothing.
 * Evidence: The six called functions draw a background, localized captions
 *   and a table with one row for each of four players. The names of the six
 *   modes are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11B068; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11B068 */
extern int D_001B9994;
extern void func_118380(void);
extern void func_119348(void);
extern void func_118C00(void);
extern void func_119880(void);
extern void func_11A0D0(void);
extern void func_11A818(void);

void func_11B068(void)
{
    switch (D_001B9994) {
    case 0:
        func_118380();
        break;
    case 1:
        func_119348();
        break;
    case 2:
        func_118C00();
        break;
    case 3:
        func_119880();
        break;
    case 4:
        func_11A0D0();
        break;
    case 5:
        func_11A818();
        break;
    }
}
