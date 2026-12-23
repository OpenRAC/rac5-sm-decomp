/* RAC5 role
 * Symbol: func_0C65B8
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C6590, which always returns 1, and
 *   without an action func_0C6598, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001EAACC and, when its
 *   result is not 0, the one in D_001EAAD0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C65B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C65B8 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001EAAD0;
extern Condition D_001EAACC;
extern int func_0C6590(void);
extern void func_0C6598(void);
void func_0C65B8(Condition condition, Action action)
{
    D_001EAACC = condition;
    D_001EAAD0 = action;
    if (condition == 0)
        D_001EAACC = func_0C6590;
    if (action == 0)
        D_001EAAD0 = func_0C6598;
}
