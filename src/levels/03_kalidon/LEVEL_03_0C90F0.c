/* RAC5 role
 * Symbol: func_0C90F0
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C90C8, which always returns 1, and
 *   without an action func_0C90D0, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_0021934C and, when its
 *   result is not 0, the one in D_00219350. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C90F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C90F0 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00219350;
extern Condition D_0021934C;
extern int func_0C90C8(void);
extern void func_0C90D0(void);
void func_0C90F0(Condition condition, Action action)
{
    D_0021934C = condition;
    D_00219350 = action;
    if (condition == 0)
        D_0021934C = func_0C90C8;
    if (action == 0)
        D_00219350 = func_0C90D0;
}
