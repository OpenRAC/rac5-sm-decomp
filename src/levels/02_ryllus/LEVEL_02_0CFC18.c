/* RAC5 role
 * Symbol: func_0CFC18
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0CFBF0, which always returns 1, and
 *   without an action func_0CFBF8, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_00215C8C and, when its
 *   result is not 0, the one in D_00215C90. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CFC18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CFC18 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00215C90;
extern Condition D_00215C8C;
extern int func_0CFBF0(void);
extern void func_0CFBF8(void);
void func_0CFC18(Condition condition, Action action)
{
    D_00215C8C = condition;
    D_00215C90 = action;
    if (condition == 0)
        D_00215C8C = func_0CFBF0;
    if (action == 0)
        D_00215C90 = func_0CFBF8;
}
