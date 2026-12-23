/* RAC5 role
 * Symbol: func_0C92E8
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_01A828 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C92E8; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C92E8 */
extern void func_01A828(int mode, int argument);

void func_0C92E8(void)
{
    func_01A828(4, 0);
}
