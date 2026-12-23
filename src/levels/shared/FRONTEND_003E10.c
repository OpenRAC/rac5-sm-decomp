/* RAC5 role
 * Symbol: func_003E10
 * Name: ReturnOne
 * Kind: descriptive
 * Subsystem: Objects / Constant callbacks
 * Confidence: high
 * Behavior: Returns 1. It takes no arguments and changes nothing.
 * Evidence: The body is only the return of 1. LEVEL_01:0x0C9308 installs
 *   such a function as the default condition of a menu step, and
 *   FRONTEND:0x020C40 calls one without using its result. What most of the
 *   other places stand for is not established.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x003E10, LEVEL_01.REL + 0x0C92E0,
 *   LEVEL_01.REL + 0x1388F8 and 595 more placements of this source; 685
 *   complete USA placements share this behavior
 */

/* FRONTEND.REL:0x003E10 */
int func_003E10(void)
{
    return 1;
}
