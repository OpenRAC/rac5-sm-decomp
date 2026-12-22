/* RAC5 role
 * Symbol: func_0EE420
 * Name: DrawResultsPage
 * Kind: descriptive
 * Subsystem: Multiplayer / Results
 * Confidence: high
 * Behavior: Draws one of six result panels, chosen by the mode number in
 *   D_0011ABB4. Other mode numbers draw nothing.
 * Evidence: The six called functions draw a background, localized captions
 *   and a table with one row for each of four players. The names of the six
 *   modes are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0EE420; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0EE420 */
extern int D_0011ABB4;
extern void func_0EB738(void);
extern void func_0EC700(void);
extern void func_0EBFB8(void);
extern void func_0ECC38(void);
extern void func_0ED488(void);
extern void func_0EDBD0(void);

void func_0EE420(void)
{
    switch (D_0011ABB4) {
    case 0:
        func_0EB738();
        break;
    case 1:
        func_0EC700();
        break;
    case 2:
        func_0EBFB8();
        break;
    case 3:
        func_0ECC38();
        break;
    case 4:
        func_0ED488();
        break;
    case 5:
        func_0EDBD0();
        break;
    }
}
