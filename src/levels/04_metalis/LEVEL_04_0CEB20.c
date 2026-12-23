/* RAC5 role
 * Symbol: func_0CEB20
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0CEAF8, which always returns 1, and
 *   without an action func_0CEB00, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_0021A18C and, when its
 *   result is not 0, the one in D_0021A190. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CEB20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CEB20 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_0021A190;
extern Condition D_0021A18C;
extern int func_0CEAF8(void);
extern void func_0CEB00(void);
void func_0CEB20(Condition condition, Action action)
{
    D_0021A18C = condition;
    D_0021A190 = action;
    if (condition == 0)
        D_0021A18C = func_0CEAF8;
    if (action == 0)
        D_0021A190 = func_0CEB00;
}
