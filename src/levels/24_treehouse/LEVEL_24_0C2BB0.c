/* RAC5 role
 * Symbol: func_0C2BB0
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_018E18 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C2BB0; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C2BB0 */
extern void func_018E18(int mode, int argument);

void func_0C2BB0(void)
{
    func_018E18(4, 0);
}
