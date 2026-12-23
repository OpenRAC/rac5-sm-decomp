/* RAC5 role
 * Symbol: func_0CB368
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0CB340, which always returns 1, and
 *   without an action func_0CB348, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_00214FCC and, when its
 *   result is not 0, the one in D_00214FD0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CB368; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CB368 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00214FD0;
extern Condition D_00214FCC;
extern int func_0CB340(void);
extern void func_0CB348(void);
void func_0CB368(Condition condition, Action action)
{
    D_00214FCC = condition;
    D_00214FD0 = action;
    if (condition == 0)
        D_00214FCC = func_0CB340;
    if (action == 0)
        D_00214FD0 = func_0CB348;
}
