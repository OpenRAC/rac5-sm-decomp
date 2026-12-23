/* RAC5 role
 * Symbol: func_0A2E20
 * Name: RunMenuEntry20
 * Kind: descriptive
 * Subsystem: Menus / Input
 * Confidence: medium
 * Behavior: Calls func_0169D0 with the code 20 and the flag 1, and ignores
 *   its result. The flag makes that function store a shared value in the
 *   player context.
 * Evidence: The menu input function passes this function as a callback next
 *   to a condition function of its menu. Codes above 10 skip the special
 *   branch of func_0169D0. What the callback stands for in the menu is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A2E20; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A2E20 */
extern int func_0169D0(int a, int b);

void func_0A2E20(void)
{
    func_0169D0(0x14, 1);
}
