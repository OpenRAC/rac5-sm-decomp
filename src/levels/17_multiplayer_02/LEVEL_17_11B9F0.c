/* RAC5 role
 * Symbol: func_11B9F0
 * Name: DrawResultsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Results
 * Confidence: high
 * Behavior: Draws one of six result panels, chosen by the mode number in
 *   D_001ABB0C. Other mode numbers draw nothing.
 * Evidence: The six called functions draw a background, localized captions
 *   and a table with one row for each of four players. The names of the six
 *   modes are not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11B9F0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11B9F0 */
extern int D_001ABB0C;
extern void func_118D08(void);
extern void func_119CD0(void);
extern void func_119588(void);
extern void func_11A208(void);
extern void func_11AA58(void);
extern void func_11B1A0(void);

void func_11B9F0(void)
{
    switch (D_001ABB0C) {
    case 0:
        func_118D08();
        break;
    case 1:
        func_119CD0();
        break;
    case 2:
        func_119588();
        break;
    case 3:
        func_11A208();
        break;
    case 4:
        func_11AA58();
        break;
    case 5:
        func_11B1A0();
        break;
    }
}
