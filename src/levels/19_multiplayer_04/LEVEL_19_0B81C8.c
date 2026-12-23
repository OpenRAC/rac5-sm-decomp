/* RAC5 role
 * Symbol: func_0B81C8
 * Name: RunMenuEntry20
 * Kind: descriptive
 * Subsystem: Menus / Input
 * Confidence: medium
 * Behavior: Calls func_018918 with the code 20 and the flag 1, and ignores
 *   its result. The flag makes that function store a shared value in the
 *   player context.
 * Evidence: The menu input function passes this function as a callback next
 *   to a condition function of its menu. Codes above 10 skip the special
 *   branch of func_018918. What the callback stands for in the menu is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B81C8; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B81C8 */
extern int func_018918(int a, int b);

void func_0B81C8(void)
{
    func_018918(0x14, 1);
}
