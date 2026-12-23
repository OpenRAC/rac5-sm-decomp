/* RAC5 role
 * Symbol: func_0C3BE8
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_019028 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C3BE8; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C3BE8 */
extern void func_019028(int mode, int argument);

void func_0C3BE8(void)
{
    func_019028(4, 0);
}
