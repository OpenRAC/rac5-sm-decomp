/* RAC5 role
 * Symbol: func_0B8750
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0B8728, which always returns 1, and
 *   without an action func_0B8730, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001AED4C and, when its
 *   result is not 0, the one in D_001AED50. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B8750; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B8750 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001AED50;
extern Condition D_001AED4C;
extern int func_0B8728(void);
extern void func_0B8730(void);
void func_0B8750(Condition condition, Action action)
{
    D_001AED4C = condition;
    D_001AED50 = action;
    if (condition == 0)
        D_001AED4C = func_0B8728;
    if (action == 0)
        D_001AED50 = func_0B8730;
}
