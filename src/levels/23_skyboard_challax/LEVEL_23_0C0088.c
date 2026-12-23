/* RAC5 role
 * Symbol: func_0C0088
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_019338 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C0088; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C0088 */
extern void func_019338(int mode, int argument);

void func_0C0088(void)
{
    func_019338(4, 0);
}
