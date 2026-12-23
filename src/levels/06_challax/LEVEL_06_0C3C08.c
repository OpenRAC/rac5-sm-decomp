/* RAC5 role
 * Symbol: func_0C3C08
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C3BE0, which always returns 1, and
 *   without an action func_0C3BE8, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001EFBCC and, when its
 *   result is not 0, the one in D_001EFBD0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C3C08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C3C08 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001EFBD0;
extern Condition D_001EFBCC;
extern int func_0C3BE0(void);
extern void func_0C3BE8(void);
void func_0C3C08(Condition condition, Action action)
{
    D_001EFBCC = condition;
    D_001EFBD0 = action;
    if (condition == 0)
        D_001EFBCC = func_0C3BE0;
    if (action == 0)
        D_001EFBD0 = func_0C3BE8;
}
