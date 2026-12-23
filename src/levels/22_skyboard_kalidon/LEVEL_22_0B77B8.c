/* RAC5 role
 * Symbol: func_0B77B8
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0B7790, which always returns 1, and
 *   without an action func_0B7798, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_0016004C and, when its
 *   result is not 0, the one in D_00160050. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B77B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B77B8 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00160050;
extern Condition D_0016004C;
extern int func_0B7790(void);
extern void func_0B7798(void);
void func_0B77B8(Condition condition, Action action)
{
    D_0016004C = condition;
    D_00160050 = action;
    if (condition == 0)
        D_0016004C = func_0B7790;
    if (action == 0)
        D_00160050 = func_0B7798;
}
