/* RAC5 role
 * Symbol: func_11C9E8
 * Name: DrawResultsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Results
 * Confidence: high
 * Behavior: Draws one of six result panels, chosen by the mode number in
 *   D_001B968C. Other mode numbers draw nothing.
 * Evidence: The six called functions draw a background, localized captions
 *   and a table with one row for each of four players. The names of the six
 *   modes are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11C9E8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11C9E8 */
extern int D_001B968C;
extern void func_119D00(void);
extern void func_11ACC8(void);
extern void func_11A580(void);
extern void func_11B200(void);
extern void func_11BA50(void);
extern void func_11C198(void);

void func_11C9E8(void)
{
    switch (D_001B968C) {
    case 0:
        func_119D00();
        break;
    case 1:
        func_11ACC8();
        break;
    case 2:
        func_11A580();
        break;
    case 3:
        func_11B200();
        break;
    case 4:
        func_11BA50();
        break;
    case 5:
        func_11C198();
        break;
    }
}
