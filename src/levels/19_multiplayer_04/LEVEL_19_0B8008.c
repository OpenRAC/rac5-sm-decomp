/* RAC5 role
 * Symbol: func_0B8008
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_018898 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B8008; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B8008 */
extern void func_018898(int mode, int argument);

void func_0B8008(void)
{
    func_018898(4, 0);
}
