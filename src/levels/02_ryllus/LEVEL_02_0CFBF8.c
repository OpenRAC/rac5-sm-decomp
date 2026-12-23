/* RAC5 role
 * Symbol: func_0CFBF8
 * Name: RequestFrontendMode4
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Requests frontend state 4 with a zero argument. It takes no
 *   input and returns nothing.
 * Evidence: func_01B188 stores the two values as state and argument in the
 *   frontend state record. The function at LEVEL_01:0x0C9308 installs this
 *   body as the default second callback of a record. What state 4 shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CFBF8; 37 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CFBF8 */
extern void func_01B188(int mode, int argument);

void func_0CFBF8(void)
{
    func_01B188(4, 0);
}
