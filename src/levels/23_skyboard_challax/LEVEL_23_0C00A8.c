/* RAC5 role
 * Symbol: func_0C00A8
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C0080, which always returns 1, and
 *   without an action func_0C0088, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001D40CC and, when its
 *   result is not 0, the one in D_001D40D0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C00A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C00A8 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001D40D0;
extern Condition D_001D40CC;
extern int func_0C0080(void);
extern void func_0C0088(void);
void func_0C00A8(Condition condition, Action action)
{
    D_001D40CC = condition;
    D_001D40D0 = action;
    if (condition == 0)
        D_001D40CC = func_0C0080;
    if (action == 0)
        D_001D40D0 = func_0C0088;
}
